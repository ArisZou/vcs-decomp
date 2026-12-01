#include "common.h"

extern "C" {

// External data symbols
extern u8 D_0070F308;
extern s32 D_0070F310;
extern s32 D_0070F314;
extern u8 D_0070F318;
extern const char* D_0072A67C;
extern void* D_0048F3D0;
extern void* D_0048F4F8;
extern s32 D_00489F24;
extern u8 D_00510480;
extern u8* D_0048F548;
extern u8* D_0048F374;
extern s32 D_00489F0C;
extern u8 D_00520D60;
extern u8 D_004CDA08;
extern void* D_0048A2A0;
extern void** D_00489F70;
extern s32 D_00488308;
extern u32 D_00729510[];
extern s32 D_006F4D14;
extern s32 D_00487424;
extern s32 D_00487A54;
extern s32 D_00487A60;
extern s32 D_0048A65C;
extern u8* D_0048FB90;
extern s32 D_0051C790;
extern s32** D_0051C798;
extern s32** D_0051C79C;
extern s32** D_0051C7A4;
extern void* D_004BC8A0;
extern u8 D_004E41E0;
extern u8 D_004E4755;
extern u8 D_004E4756;
extern u8 D_004E4757;
extern u8 D_004CDA0E;
extern s32 D_00489F5C;
extern s32 D_00489F60;
extern s32 D_00489F64;
extern s32 D_00489F68;
extern s32 D_00489F6C;
extern s32 D_0048A674;
extern s32 D_004CD338;
extern s32 D_004CD33C;
extern s32 D_0048FDB8;

extern const char D_004BC788[];
extern const char D_004BC7C0[];
extern const char D_004BC8A8[];
extern const char D_004BC8B8[];
extern const char D_004BC8C8[];
extern const char D_004BC8F0[];
extern const char D_004BC8F8[];
extern const char D_004BC910[];
extern const char D_004BC920[];
extern const char D_004BC930[];
extern const char D_004BC940[];
extern const char D_004BC958[];
extern const char D_004BC968[];
extern const char D_004BC970[];
extern const char D_004BC978[];
extern const char D_004BC990[];
extern const char D_004BC9A0[];
extern const char D_004BC9B8[];
extern const char D_004BC9D0[];
extern const char D_004BC9E8[];
extern const char D_004BC9F8[];
extern const char D_004BCA08[];
extern const char D_004BCA10[];
extern const char D_004BCBA0[];
extern const char D_004BCBB0[];
extern const char D_004BCBC0[];
extern const char D_004BCBD0[];
extern const char D_004BCBE0[];
extern const char D_004BCBF8[];
extern const char D_004BCA18[];
extern const char D_004BCA20[];
extern const char D_004BCA28[];
extern const char D_004BCA30[];
extern const char D_004BCA38[];
extern const char D_004BCA40[];
extern const char D_004BCA48[];
extern const char D_004BCA58[];
extern const char D_004BCA60[];
extern const char D_004BCA68[];
extern const char D_004BCA70[];
extern const char D_004BCA78[];
extern const char D_004BCA80[];
extern const char D_004BCA88[];
extern const char D_004BCA90[];
extern const char D_004BCA98[];
extern const char D_004BCAA0[];
extern const char D_004BCAA8[];
extern const char D_004BCAB0[];
extern const char D_004BCAB8[];
extern const char D_004BCAC0[];
extern const char D_004BCAC8[];
extern const char D_004BCAD8[];
extern const char D_004BCAE0[];
extern const char D_004BCAE8[];
extern const char D_004BCAF0[];
extern const char D_004BCAF8[];
extern const char D_004BCB00[];
extern const char D_004BCB08[];
extern const char D_004BCB10[];
extern const char D_004BCB18[];
extern const char D_004BCB28[];
extern const char D_004BCB30[];
extern const char D_004BCB38[];
extern const char D_004BCB40[];
extern const char D_004BCB48[];
extern const char D_004BCB50[];
extern const char D_004BCB58[];
extern const char D_004BCB60[];
extern const char D_004BCB68[];
extern const char D_004BCB78[];
extern const char D_004BCB80[];
extern const char D_004BCB90[];
extern const char D_004BCC08[];
extern const char D_004BCC10[];
extern const char D_004BCC20[];
extern const char D_004BCC30[];
extern const char D_004BCC40[];
extern const char D_004BCC50[];
extern const char D_004BCC60[];
extern const char D_004BCC78[];
extern const char D_004BCCB0[];
extern const char D_004BCCB8[];

// External functions
void* FUN_00471400(void);
void FUN_00471458(void);
void FUN_00470fa8(void);
void FUN_00470cf8(void);
void FUN_00471a48(void);
void* FUN_002bd148(s32 size);
void FUN_002bd1a8(void* ptr);
void FUN_0046fcf0(void* ptr);
void* FUN_0046fc98(u32 size);
void FUN_003a5b40(void);
s32 FUN_003a5830(const char* name);
s32 FUN_003a57c8(const char* name);
void* FUN_00241a18(void* txdStore);
void FUN_0021fa38(void* dict, s32 size, s32 flags, s32 unk);
void FUN_003a5f60(void* dict, s32 slot);
void FUN_003a5b98(s32 slot);
void FUN_003a5b68(void);
void FUN_003a5da8(s32 slot);
void FUN_003a5988(s32 slot, s32 a, s32 b);
s32 FUN_0045d41c(const char* a, const char* b);
void FUN_003ce330(void* page);
void FUN_003cde90(void* page);
void FUN_003cdff8(void* page);
s32 FUN_002af658(void* obj);
s32 FUN_00276bf0(void* obj, s32 idx);
s32 FUN_003adee0(u8 arg);
void FUN_003ac960(void);
void FUN_00175408(s32 x, s32 y, s32 w, s32 h);
void FUN_003dfdd8(void);
void* FUN_003dfb58(void* mem);
void* FUN_00262c70(void* obj);
void FUN_003dfc10(void* a, void* b, const char* name);
void FUN_002615e0(void* obj, s16 val);
void FUN_002615f0(void* obj, s16 val);
void FUN_003e0ad0(void* obj);
void FUN_003a5ad8(void* arg);
s32 FUN_00370b18(void);
u32 FUN_00370b70(void);
u32 FUN_00370b80(void);
u32 FUN_00370b90(void);
s32 FUN_00370b60(void);
u32 FUN_00370ba0(void);
void FUN_002f71a0(s32 a, s32 b, u32 c, u32 d, u32 e, s64 f);
void FUN_002f72c8(s32 a, s32 b, u32 c, s32 d);
void FUN_002f7908(void);
void FUN_00266738(u32 a, u32 b, s32 c, s32 d, s32 e, s32 f, u32 g, u32 h);
s32 FUN_002af668(void* obj);
void FUN_002af670(void* obj, s32 val);
void FUN_002af278(void* obj, u8 val);
void* FUN_002852a8(s32 idx);
s32 FUN_00286d78(void* pad);
s32 FUN_00286d28(void* pad);
s32 FUN_00287300(void* pad);
s32 FUN_002874e0(void* pad);
s32 FUN_002872a8(void* pad);
s32 FUN_00287490(void* pad);
s32 FUN_00287358(void* pad);
s32 FUN_00287530(void* pad);
s32 FUN_002873b0(void* pad);
s32 FUN_00287580(void* pad);
void FUN_00283788(void* ptr);
void FUN_00284390(void);
void FUN_003cdc58(void* page, s32 flags);
void FUN_003cbd78(void);
void FUN_002f4d58(void);
void FUN_002f4d68(void);
void FUN_002f4858(void);
void FUN_002f4d30(void);
void FUN_002fa8c8(void* obj);
void FUN_002fa908(void* obj, u8 val);
void FUN_0010e2c8(void* obj, u8 val);
void FUN_003cf588(void* page);
void FUN_003cf4e0(void* page);
void FUN_003ce260(void* page);
void FUN_003ce370(void* page, void* str);
void FUN_003cddd0(void* page);
void FUN_003cdf20(void* page);
s32 FUN_00108640(void);
void FUN_00473bc0(void);
void FUN_0017c350(void* obj, s32 val);
s32 FUN_00461b00(const char* a, const char* b);
u32 FUN_0045d680(const char* s);
void FUN_0045d568(char* dst, const char* src);
void FUN_0045d14c(char* dst, const char* src);
void* FUN_003cd978(void* mem, const char* name);
s32 FUN_0021cd20(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void FUN_0021dad8(s32 a);
void FUN_0021e160(s32 a);
void FUN_0021e170(s32 a, s32 b, s32 c, s32 d);
void FUN_003dfc50(void);
void FUN_0019b118(void);
void FUN_002bf1d8(f32 x1, f32 y1, f32 x2, f32 y2, void* rect);
void FUN_003287d8(void* col, u8 r, u8 g, u8 b, u8 a);
void FUN_003e0b10(void* rect, void* col, s32 a);
void FUN_003f4000(s32 a);
void FUN_003f3c30(void);
void FUN_0017a818(f32 a, f32 b, f32 c, f32 d, void* rect);
void FUN_003f4050(void* rect);
void FUN_003f41e0(s32 a);
void FUN_00470e40(void* col, s32 a, s32 r, s32 g, s32 b);
void FUN_003f4020(void* col);
void FUN_003f40b0(f32 a);
void* FUN_003fb340(void* mem);
void* FUN_003fb1a8(void* obj, const char* s);
void FUN_003f3d10(void* s, s32 a, s32 b);
void FUN_00471070(void* s, const char* lit, void* tmp);
void* FUN_002615d8(void);
s32 FUN_002615e8(void* tex);
s32 FUN_002615f8(void* tex);
s32 FUN_003f4010(void);
void FUN_003dfce8(f32 u0, f32 v0, f32 u1, f32 v1, f32 u2, f32 v2, f32 u3, f32 v3, void* rect, void* col);
f32 FUN_0044a1e8(f32 x);
void* FUN_002bb658(void);
s32 FUN_003f4250(void);
void* FUN_002bc730(void* a, s32 b);
s32 FUN_003f4270(void);
s32* FUN_0047e960(void* mem, void* a, void* b);
void FUN_0018a240(void* obj);
void FUN_00285230(void);
void FUN_003cbda0(void);
void FUN_00189150(void);
s32 FUN_002af270(void* obj);
s32 FUN_002af330(void* obj);
void FUN_002fa808(void* obj, s32 a, s32 b);
void FUN_002fa3d0(void* obj);
void FUN_00286e90(void);
void* FUN_003ce150(void* page, void* str);
s32 FUN_004109a0(void* elem);
void FUN_003e0c18(void* rect, void* c1, void* c2, void* c3, void* c4);
void* FUN_0045cebc(void* dst, const void* src, s32 len);
void FUN_004108c8(void* elem, s32 val);
void FUN_004106b0(void* elem, s32 a, s32 b, void* c, void* d);
void FUN_003ce1f8(void* page, void* str);
void FUN_0017c408(void* obj, s64 a, s64 b);
void FUN_00175198(s32 a, s32 b);
s32 FUN_00277688(void* obj, s32 idx);
void FUN_00474258(void* str);
void FUN_00470f88(void* str);
extern u8 D_0047FA50;
extern u8 D_0047A7D0;

struct CMenuManager {
    void* m_masterPage;      // 0x00
    void** m_pagesBegin;     // 0x04
    void** m_pagesEnd;       // 0x08
    void* m_unk0C;           // 0x0C
    void** m_pagesCap;       // 0x10
    void** m_mpPagesBegin;   // 0x14
    void** m_mpPagesEnd;     // 0x18
    void* m_unk1C;           // 0x1C
    void** m_mpPagesCap;     // 0x20
    s8 m_activePage;         // 0x24
    s8 m_activeMpPage;       // 0x25
    u8 m_pad26[2];           // 0x26
    s32 m_unk28;             // 0x28
    s32 m_unk2C;             // 0x2C
    s32 m_unk30[3];          // 0x30
    s32 m_unk3C;             // 0x3C
    s32 m_bActive;           // 0x40
    s32 m_bTxdLoaded;        // 0x44
    s32 m_bMpTxdLoaded;      // 0x48
    s32 m_unk4C;             // 0x4C
    s32 m_unk50;             // 0x50
    s32 m_unk54;             // 0x54
    s32 m_unk58;             // 0x58
    s32 m_unk5C;             // 0x5C
    s32 m_unk60;             // 0x60
    const char* m_unk64;     // 0x64
    s32 m_unk68;             // 0x68
    s32 m_txdSlot;           // 0x6C
    s32 m_unk70;             // 0x70
    s32 m_unk74;             // 0x74
    s32 m_unk78;             // 0x78
    s32 m_unk7C;             // 0x7C
    s32 m_unk80;             // 0x80
    u8 m_unk84;              // 0x84
    u8 m_pad85[3];           // 0x85
    s32 m_unk88;             // 0x88
};

// Forward declarations for internal calls
void FUN_003b4b30(CMenuManager* self, s32 flag);
void FUN_003b4e00(CMenuManager* self);
void FUN_003b4eb0(CMenuManager* self);
void FUN_003b4fd8(CMenuManager* self);
s32 FUN_003b5130(CMenuManager* self);
void* FUN_003b5960(CMenuManager* self, const char* name);
void* FUN_003b5a48(CMenuManager* self, const char* name, s32* outIdx);
void* FUN_003b5ba8(CMenuManager* self);
void FUN_003b5bd8(CMenuManager* self, const char* name);
void FUN_003b6218(CMenuManager* self);
void FUN_003b6250(CMenuManager* self);
s32 FUN_003b62d8(CMenuManager* self);
s32 FUN_003b62f0(CMenuManager* self, const char* name);
s32 FUN_003b6488(CMenuManager* self, const char* a, const char* b);
s32 FUN_003b6628(CMenuManager* self, const char* name);
s32 FUN_003b67c0(CMenuManager* self);
void FUN_003b6890(CMenuManager* self);
void FUN_003b6910(CMenuManager* self, s32 val);
void FUN_003b6b28(CMenuManager* self, s32 val);
void* FUN_003cdae0(void* mem, const char* a, const char* b);
void FUN_003b5380(CMenuManager* self);
void FUN_003b6c20(CMenuManager* self, s32 val);
void FUN_003b6c28(CMenuManager* self, s32 a, void* b, void* c);
void FUN_003b6d38(CMenuManager* self, s32 a, void* b, void* c);
void FUN_003b7ba8(CMenuManager* self, const char* name);
s32 FUN_003b8698(CMenuManager* self, const char* pageName, const char* elemName, u8 state);
void FUN_003b9890(s32 mode);
void FUN_003b6b38(CMenuManager* self);
void FUN_003b6e48(CMenuManager* self, s32 a, s32 b);
void FUN_003b7428(CMenuManager* self);
void FUN_003b74d0(CMenuManager* self);
void FUN_003b7898(CMenuManager* self, s8 val);
void FUN_003b78b0(CMenuManager* self);
void FUN_003b7938(CMenuManager* self);
void FUN_003b7aa8(CMenuManager* self, const char* name);
void FUN_003b8248(CMenuManager* self, const char* name);
void FUN_003b85a0(CMenuManager* self);
void FUN_003b85d8(CMenuManager* self);
s32 FUN_003b85f8(CMenuManager* self, void* page);
void* FUN_003b9938(void* p);
void FUN_003b9968(s32 a, s32 b);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b4430(void) {
    s32 a = FUN_00370b18();
    u32 b = FUN_00370b70();
    u32 c = FUN_00370b80();
    u32 d = FUN_00370b90();
    s32 e = FUN_00370b60();
    u32 f = FUN_00370ba0();
    FUN_002f71a0(0, a << 0xB, b, c, d, -1);
    FUN_002f72c8(0, e << 0xB, f, 0);
    s32 idx = D_00488308;
    D_00729510[idx * 2 + 1] = 0x47;
    D_00729510[idx * 2] = 0x30002;
    D_00488308 = idx + 1;
    FUN_002f7908();
    FUN_00266738(b, c, 0, 0, 0, 0, 0x800 - (b >> 1), 0x800 - (c >> 1));
    FUN_002f71a0(0, a << 0xB, b, c, d, 0);
    FUN_002f72c8(0, e << 0xB, f, 0);
    FUN_002f7908();
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4430);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B4580);

void FUN_003b4588(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        D_0070F308 = 0x3B;
        D_0072A67C = D_004BC788;
    }
}

void FUN_003b45c0(void) {
    FUN_003b4588(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B45E0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CMenuManager* FUN_003b45e8(CMenuManager* self) {
    self->m_masterPage = NULL;
    self->m_pagesBegin = NULL;
    self->m_pagesEnd = NULL;
    self->m_pagesCap = NULL;
    self->m_mpPagesBegin = NULL;
    self->m_mpPagesEnd = NULL;
    self->m_mpPagesCap = NULL;
    self->m_unk28 = 0;
    self->m_unk3C = 0;
    self->m_bActive = 0;
    self->m_bTxdLoaded = 0;
    self->m_bMpTxdLoaded = 0;
    self->m_unk4C = 0;
    self->m_unk50 = 0;
    self->m_unk54 = 0;
    self->m_unk58 = 0;
    self->m_unk5C = 0;
    self->m_unk60 = 0;
    self->m_unk64 = NULL;
    self->m_unk68 = 0;
    self->m_txdSlot = 0;
    self->m_unk70 = 0;
    self->m_unk7C = 1;
    self->m_unk80 = 0;
    self->m_unk84 = 0;
    self->m_unk88 = 0;
    self->m_activeMpPage = -1;
    self->m_activePage = -1;

    s32* cb = FUN_0047e960(FUN_002bd148(0x14), D_004BC8A0, self);
    if (cb != NULL) {
        *cb += 1;
    }
    s32** cur = D_0051C79C;
    if (cur == D_0051C7A4) {
        s32 one = 1;
        s32 sz = (s32)(cur - D_0051C798);
        s32* pAdd = &one;
        if (sz != 0) {
            pAdd = &sz;
        }
        u32 bytes = (u32)(sz + *pAdd) * 4;
        s32** newBuf;
        if (sz + *pAdd == 0) {
            bytes = 0;
            newBuf = NULL;
        } else if (bytes < 0x101) {
            newBuf = (s32**)FUN_0046fc98(bytes);
        } else {
            newBuf = (s32**)FUN_002bd148(bytes);
        }
        s32** dst = newBuf;
        for (s32** src = D_0051C798; src != cur; src++, dst++) {
            if (dst != NULL) {
                s32* elem = *src;
                *dst = elem;
                if (elem != NULL) {
                    *elem += 1;
                }
            }
        }
        if (one == 1) {
            if (dst != NULL) {
                *dst = cb;
                if (cb != NULL) {
                    *cb += 1;
                }
            }
            dst++;
        } else {
            for (s32 k = one; k != 0; k--, dst++) {
                if (dst != NULL) {
                    *dst = cb;
                    if (cb != NULL) {
                        *cb += 1;
                    }
                }
            }
        }
        s32** end = D_0051C79C;
        for (s32** p = D_0051C798; p != end; p++) {
            s32* elem = *p;
            if (elem != NULL) {
                *elem -= 1;
                if (*elem == 0) {
                    FUN_002bd1a8(elem);
                }
            }
        }
        if (D_0051C798 != NULL) {
            if (((u32)((s32)D_0051C7A4 - (s32)D_0051C798)) < 0x101) {
                FUN_0046fcf0(D_0051C798);
            } else {
                FUN_002bd1a8(D_0051C798);
            }
        }
        D_0051C7A4 = (s32**)((u8*)newBuf + bytes);
        D_0051C798 = newBuf;
        D_0051C79C = dst;
    } else {
        if (cur != NULL) {
            *cur = cb;
            if (cb != NULL) {
                *cb += 1;
            }
        }
        D_0051C79C = cur + 1;
    }
    if (D_0051C790 != 0) {
        typedef void (*Fn)(s32*, s32);
        (*(Fn*)(cb[1] + 8))(cb, 0);
    }
    if (cb != NULL) {
        *cb -= 1;
        if (*cb == 0) {
            FUN_002bd1a8(cb);
        }
    }
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b45e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b4958(CMenuManager* self, s32 __in_chrg) {
    if (FUN_003b5130(self) != 0) {
        FUN_003b4e00(self);
    }
    FUN_003b4eb0(self);
    if (self->m_mpPagesBegin != NULL) {
        u32 bytes = (u32)(self->m_mpPagesCap - self->m_mpPagesBegin) * 4;
        if (bytes < 0x101) {
            FUN_0046fcf0(self->m_mpPagesBegin);
        } else {
            FUN_002bd1a8(self->m_mpPagesBegin);
        }
    }
    if (self->m_pagesBegin != NULL) {
        u32 bytes = (u32)(self->m_pagesCap - self->m_pagesBegin) * 4;
        if (bytes < 0x101) {
            FUN_0046fcf0(self->m_pagesBegin);
        } else {
            FUN_002bd1a8(self->m_pagesBegin);
        }
    }
    if (self->m_masterPage != NULL) {
        FUN_003cdc58(self->m_masterPage, 3);
    }
    if ((__in_chrg & 1) != 0) {
        FUN_002bd1a8(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4958);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b4a48(CMenuManager* self, s32 code) {
    if (self->m_unk70 == 0) {
        return;
    }
    if (code < 3) {
        if (code > 0) {
            FUN_003b6890(self);
        }
    } else if (code == 3) {
        FUN_003b67c0(self);
        FUN_003b6b38(self);
        const char** cur = (const char**)FUN_003b5ba8(self);
        if (FUN_0045d41c(*cur, D_004BC8A8) == 0 ||
            FUN_0045d41c(*(const char**)FUN_003b5ba8(self), D_004BC8B8) == 0) {
            FUN_003b6e48((CMenuManager*)FUN_00471400(), 1, 0);
            CMenuManager* mgr = (CMenuManager*)FUN_00471400();
            mgr->m_unk60 = 0;
            mgr->m_unk64 = D_004BC8B8;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4a48);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B4B28);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b4b30(CMenuManager* self, s32 flag) {
    u8 str1[16];
    u8 str2[16];
    bool ok = true;
    FUN_0018a240(&D_004E41E0);
    FUN_00285230();
    if (self->m_unk3C != 0 || self->m_unk54 != 0) {
        ok = false;
        if (self->m_unk54 != 0 && self->m_unk60 != 0) {
            ok = true;
        }
    }
    if (!ok) {
        return;
    }
    self->m_unk70 = 1;
    FUN_003b6b28(self, 0);
    FUN_003cbda0();
    FUN_002f4d58();
    FUN_003b6910((CMenuManager*)FUN_00471400(), 0);
    FUN_003b78b0(self);
    FUN_003b67c0(self);
    FUN_003b6b38(self);
    if (flag != 0) {
        self->m_unk84 = 0;
        self->m_unk7C = D_004E4757;
        if (D_004E4756 == 'n' || D_004E4755 == 'n') {
            self->m_unk7C = 1;
        }
        FUN_00189150();
        if (D_0048F3D0 == NULL) {
            FUN_00470fa8();
        }
        s32 lang = FUN_002af270(D_0048F3D0);
        self->m_unk80 = lang;
        if (lang == 9) {
            if (D_0048F3D0 == NULL) {
                FUN_00470fa8();
            }
            if (FUN_002af330(D_0048F3D0) != 1) {
                if (D_0048F3D0 == NULL) {
                    FUN_00470fa8();
                }
                FUN_002af278(D_0048F3D0, 0);
            }
        }
    }
    FUN_002fa808(&D_00520D60, 0xAA, 0);
    FUN_002fa908(&D_00520D60, 0);
    FUN_002fa3d0(&D_00520D60);
    self->m_unk88 = D_004CDA0E;
    FUN_0010e2c8(&D_004CDA08, 0x7F);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    D_0048F548[0x1AD9] = 1;
    if (self->m_unk64 == NULL) {
        if (D_0048A65C == 0) {
            FUN_003ce330(self->m_masterPage);
            FUN_003b7898(self, 0);
            FUN_003b6218(self);
        } else {
            if (D_00487A54 == 0) {
                FUN_003b5bd8(self, D_004BC940);
            } else {
                FUN_003b5bd8(self, D_004BC930);
            }
            FUN_003b6250(self);
        }
    } else {
        FUN_003b5bd8(self, self->m_unk64);
        FUN_003b6250(self);
        if (FUN_0045d41c(self->m_unk64, D_004BC8A8) == 0 ||
            FUN_0045d41c(self->m_unk64, D_004BC8B8) == 0) {
            FUN_003b7898(self, 1);
            FUN_00471070(str1, D_004BC920, str2);
            FUN_003ce370(self->m_masterPage, str1);
            self->m_unk64 = NULL;
        } else {
            self->m_unk64 = NULL;
        }
    }
    self->m_bActive = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4b30);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b4e00(CMenuManager* self) {
    if (self->m_unk54 == 0) {
        if (D_0048F3D0 == 0) {
            FUN_00470fa8();
        }
        if (FUN_002af668(D_0048F3D0) != 0) {
            FUN_003b7938(self);
        }
        void* pad = FUN_002852a8(0);
        if (FUN_00286d78(pad) != 0) {
            u8* p0 = (u8*)FUN_002852a8(0);
            FUN_00283788(p0 + 2);
            u8* p1 = (u8*)FUN_002852a8(0);
            FUN_00283788(p1 + 0x32);
        }
        FUN_003b6890(self);
        FUN_003b4fd8(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4e00);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b4eb0(CMenuManager* self) {
    if (self->m_bMpTxdLoaded != 0) {
        if (self->m_masterPage != NULL) {
            FUN_003cdc58(self->m_masterPage, 3);
        }
        self->m_masterPage = NULL;
        u32 i = 0;
        if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
            do {
                if (self->m_pagesBegin[i] != NULL) {
                    FUN_003cdc58(self->m_pagesBegin[i], 3);
                }
                i++;
            } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
        }
        self->m_pagesEnd = self->m_pagesBegin;
        i = 0;
        if ((u32)(self->m_mpPagesEnd - self->m_mpPagesBegin) != 0) {
            do {
                if (self->m_mpPagesBegin[i] != NULL) {
                    FUN_003cdc58(self->m_mpPagesBegin[i], 3);
                }
                i++;
            } while (i < (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin));
        }
        self->m_mpPagesEnd = self->m_mpPagesBegin;
        self->m_bMpTxdLoaded = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4eb0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b4fd8(CMenuManager* self) {
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    D_0048F548[0x1AD9] = 0;
    self->m_unk70 = 0;
    D_00489F0C = 0;
    FUN_003cbd78();
    FUN_002f4d68();
    FUN_002fa8c8(&D_00520D60);
    if (self->m_unk80 == 9 && self->m_unk84 == 0) {
        if (D_0048F3D0 == NULL) {
            FUN_00470fa8();
        }
        FUN_002af278(D_0048F3D0, (u8)self->m_unk80);
    }
    FUN_002fa908(&D_00520D60, (u8)self->m_unk7C);
    FUN_0010e2c8(&D_004CDA08, (u8)self->m_unk88);
    u32 i = 0;
    if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
        do {
            FUN_003cf588(self->m_pagesBegin[i]);
            i++;
        } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
    }
    self->m_bActive = 0;
    if (D_0048F374 == NULL) {
        FUN_00470cf8();
    }
    *(s32*)(D_0048F374 + 0x2428) = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4fd8);
#endif

s32 FUN_003b5130(CMenuManager* self) {
    return self->m_bActive;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b5138(CMenuManager* self) {
    FUN_003b7428(self);
    if ((D_006F4D14 == 0 || D_00487424 != 0) && self->m_unk68 == 0 && D_00487A60 == 0) {
        u8* pad = (u8*)FUN_002852a8(0);
        bool triggered = false;
        if ((*(u16*)(pad + 0x96) & 0x200) == 0) {
            u8* pad2 = (u8*)FUN_002852a8(0);
            if (*(s16*)(pad2 + 0x22) != 0 && *(s16*)(pad2 + 0x52) == 0) {
                triggered = true;
            }
        }
        if (!triggered) {
            void* pad3 = FUN_002852a8(0);
            if ((FUN_00286d78(pad3) == 0 || self->m_unk28 == 0 || FUN_003b5130(self) == 0) &&
                D_0048A65C == 0 && self->m_unk30[0] == 0) {
                if (self->m_unk50 != 0 && FUN_00108640() == 0) {
                    self->m_unk50 = 0;
                    FUN_003b4e00(self);
                }
                goto check_active;
            }
        }
        if (FUN_003b5130(self) == 0) {
            self->m_unk30[0] = 0;
            FUN_003b4b30(self, 1);
            if (D_0048A65C != 0) {
                D_0048A65C = 0;
            }
        } else if (FUN_00108640() == 0) {
            FUN_003b4e00(self);
        }
    } else if (self->m_unk50 != 0 && FUN_00108640() == 0) {
        self->m_unk50 = 0;
        FUN_003b4e00(self);
    }

check_active:
    if (FUN_003b5130(self) != 0 && self->m_unk68 == 0) {
        if (FUN_003b62d8(self) != 0) {
            if (D_0048FB90 == NULL) {
                FUN_00473bc0();
            }
            if (*(s32*)(D_0048FB90 + 0x1F0) != 0) {
                if (D_0048FB90 == NULL) {
                    FUN_00473bc0();
                }
                FUN_0017c350(D_0048FB90, 0);
            }
        }
        FUN_003cddd0(self->m_masterPage);
        u32 count = (u32)(self->m_pagesEnd - self->m_pagesBegin);
        if ((count & 0xFF) != 0) {
            s8 idx = self->m_activePage;
            if (idx >= 0 && (u32)idx <= count && self->m_pagesBegin[idx] != NULL) {
                FUN_003cddd0(self->m_pagesBegin[idx]);
            }
        }
        if (FUN_003b5130(self) != 0 && self->m_unk68 == 0) {
            FUN_003b5380(self);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5138);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b5380(CMenuManager* self) {
    if (self->m_unk28 == 0) {
        u32 count = (u32)(self->m_pagesEnd - self->m_pagesBegin);
        if ((count & 0xFF) != 0) {
            s8 idx = self->m_activePage;
            if (idx >= 0 && (u32)idx <= count && self->m_pagesBegin[idx] != NULL) {
                FUN_003cdff8(self->m_pagesBegin[idx]);
            }
        }
    } else {
        FUN_003cdff8(self->m_masterPage);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5380);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b53f8(CMenuManager* self) {
    s32 str[4];
    u8 strTmp[16];
    u8 c0[16];
    u8 c1[16];

    if (FUN_003b5130(self) == 0) {
        return;
    }
    s32 mode = self->m_unk4C;
    if (mode == 1) {
        FUN_002bf1d8(0.0f, 0.0f, 640.0f, 448.0f, str);
        FUN_003287d8(c1, 0, 0, 0, 0xFF);
        FUN_003e0b10(str, c1, 1);
    } else if (mode == 0) {
        u32 count = (u32)(self->m_pagesEnd - self->m_pagesBegin);
        if ((count & 0xFF) != 0) {
            s8 idx = self->m_activePage;
            if (idx >= 0 && (u32)idx <= count && self->m_pagesBegin[idx] != NULL) {
                FUN_003cdf20(self->m_pagesBegin[idx]);
            }
        }
        FUN_003cdf20(self->m_masterPage);
        u32 mpCount = (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin);
        if (mpCount != 0) {
            s8 idx = self->m_activeMpPage;
            if (idx >= 0 && (u32)idx < mpCount && self->m_mpPagesBegin[idx] != NULL) {
                FUN_003cdf20(self->m_mpPagesBegin[idx]);
            }
        }
    } else if (mode == 3) {
        u32 count = (u32)(self->m_pagesEnd - self->m_pagesBegin);
        if ((count & 0xFF) != 0) {
            s8 idx = self->m_activePage;
            if (idx >= 0 && (u32)idx <= count && self->m_pagesBegin[idx] != NULL) {
                FUN_003cdf20(self->m_pagesBegin[idx]);
            }
        }
        u32 mpCount = (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin);
        if (mpCount != 0) {
            s8 idx = self->m_activeMpPage;
            if (idx >= 0 && (u32)idx < mpCount && self->m_mpPagesBegin[idx] != NULL) {
                FUN_003cdf20(self->m_mpPagesBegin[idx]);
            }
        }
        void* curPage = self->m_pagesBegin[self->m_activePage];
        if (FUN_0045d41c(*(const char**)curPage, D_004BC910) == 0 ||
            FUN_0045d41c(*(const char**)self->m_pagesBegin[self->m_activePage], D_004BC8F8) == 0) {
            FUN_00471070(str, D_004BC958, strTmp);
            void* elem = FUN_003ce150(self->m_pagesBegin[self->m_activePage], str);
            if (str[0] != 0) {
                if ((u32)(str[3] - str[0]) < 0x101) {
                    FUN_0046fcf0((void*)str[0]);
                } else {
                    FUN_002bd1a8((void*)str[0]);
                }
            }
            if (elem != NULL && FUN_004109a0(elem) != 0) {
                FUN_002bf1d8(15.0f, 262.0f, 165.0f, 247.0f, str);
                c0[0] = 0; c0[1] = 0; c0[2] = 0; c0[3] = 0xFF;
                c0[4] = 0; c0[5] = 0; c0[6] = 0; c0[7] = 0xFF;
                c0[8] = 0; c0[9] = 0; c0[10] = 0; c0[11] = 0xFF;
                c0[12] = 0; c0[13] = 0; c0[14] = 0; c0[15] = 0xFF;
                FUN_003e0c18(str, &c0[0], &c0[4], &c0[8], &c0[12]);
            }
        }
    }
    if (FUN_00108640() == 0) {
        FUN_00286e90();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b53f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b5758(CMenuManager* self, s32* outKey) {
    if (D_00487A60 == 0) {
        u8* pad = (u8*)FUN_002852a8(0);
        if ((*(u16*)(pad + 0x96) & 0x200) == 0) {
            s32 key = 3;
            if (FUN_00287300(FUN_002852a8(0)) == 0 && FUN_002874e0(FUN_002852a8(0)) == 0) {
                key = 2;
                if (FUN_002872a8(FUN_002852a8(0)) == 0 && FUN_00287490(FUN_002852a8(0)) == 0) {
                    if (FUN_00287358(FUN_002852a8(0)) != 0 || FUN_00287530(FUN_002852a8(0)) != 0) {
                        *outKey = 0;
                        return 1;
                    }
                    key = 1;
                    if (FUN_002873b0(FUN_002852a8(0)) == 0 && FUN_00287580(FUN_002852a8(0)) == 0) {
                        key = 5;
                        if (FUN_00286d78(FUN_002852a8(0)) == 0) {
                            key = 4;
                            if (FUN_00286d28(FUN_002852a8(0)) == 0) {
                                *outKey = 7;
                                return 0;
                            }
                        }
                    }
                }
            }
            *outKey = key;
            return 1;
        }
    }
    *outKey = 7;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5758);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B58B0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_003b58d8(CMenuManager* self, u32 idx) {
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    if (FUN_002af658(D_0048F3D0) != 0) {
        idx += 6;
    }
    if (idx < (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin)) {
        return self->m_mpPagesBegin[idx];
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b58d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_003b5960(CMenuManager* self, const char* name) {
    if (name == D_004BC968) {
        return self->m_masterPage;
    }
    void* wide = FUN_003b5a48(self, name, NULL);
    if (wide != NULL) {
        return wide;
    }
    u32 i = 0;
    if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
        do {
            void* page = self->m_pagesBegin[i];
            if (FUN_00461b00(*(const char**)page, name) == 0) {
                return page;
            }
            i++;
        } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5960);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_003b5a48(CMenuManager* self, const char* name, s32* outIdx) {
    char buf[256];
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    if (FUN_002af658(D_0048F3D0) != 0) {
        u32 lenName = FUN_0045d680(name);
        u32 lenWide = FUN_0045d680(D_004BC970);
        if (lenWide < lenName && FUN_00461b00(name + (lenName - lenWide), D_004BC970) == 0) {
            FUN_0045d568(buf, name);
        } else {
            FUN_0045d568(buf, name);
            FUN_0045d14c(buf, D_004BC970);
        }
        u32 i = 0;
        if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
            do {
                void* page = self->m_pagesBegin[i];
                if (outIdx != NULL) {
                    *outIdx = (s32)i;
                }
                if (FUN_00461b00(*(const char**)page, buf) == 0) {
                    return page;
                }
                i++;
            } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5a48);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_003b5ba8(CMenuManager* self) {
    if (self->m_unk28 == 0) {
        return self->m_pagesBegin[self->m_activePage];
    }
    return self->m_masterPage;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5ba8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b5bd8(CMenuManager* self, const char* name) {
    s32 str1[4], str2[4];
    u8 tmp1[16], tmp2[16];
    s32 idx;
    if (name == D_004BC7C0) {
        self->m_activePage = -1;
        return;
    }
    if (FUN_0045d41c(name, D_004BC978) == 0) {
        FUN_003b6c20(self, 5);
        FUN_003b5bd8(self, D_004BC990);
        FUN_00471070(str1, D_004BC9A0, tmp1);
        void* elem = FUN_003ce150(self->m_pagesBegin[self->m_activePage], str1);
        if (str1[0] != 0) {
            if ((u32)(str1[3] - str1[0]) < 0x101) {
                FUN_0046fcf0((void*)str1[0]);
            } else {
                FUN_002bd1a8((void*)str1[0]);
            }
        }
        if (elem == NULL) return;
        typedef s32 (*DynCastFn)(void*, void*);
        void* vtbl = *(void**)((u8*)elem + 0x28);
        if (((DynCastFn*)(vtbl))[3](elem, &D_0047FA50) == 0) return;
        void* casted = ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047FA50) ? elem : NULL;
        FUN_004108c8(casted, 4);
        FUN_00471070(str1, D_004BC7C0, tmp2);
        FUN_00471070(str2, D_004BC7C0, tmp1);
        FUN_003b6c28(self, 8, str1, str2);
        if (str2[0] != 0) {
            if ((u32)(str2[3] - str2[0]) < 0x101) FUN_0046fcf0((void*)str2[0]);
            else FUN_002bd1a8((void*)str2[0]);
        }
        if (str1[0] != 0) {
            if ((u32)(str1[3] - str1[0]) < 0x101) FUN_0046fcf0((void*)str1[0]);
            else FUN_002bd1a8((void*)str1[0]);
        }
        return;
    }
    if (FUN_0045d41c(name, D_004BC9B8) == 0) {
        FUN_003b6c20(self, 6);
        FUN_003b5bd8(self, D_004BC990);
        FUN_00471070(str1, D_004BC9A0, tmp1);
        void* elem = FUN_003ce150(self->m_pagesBegin[self->m_activePage], str1);
        if (str1[0] != 0) {
            if ((u32)(str1[3] - str1[0]) < 0x101) FUN_0046fcf0((void*)str1[0]);
            else FUN_002bd1a8((void*)str1[0]);
        }
        if (elem == NULL) return;
        typedef s32 (*DynCastFn)(void*, void*);
        if (((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047FA50) == 0) return;
        void* casted = ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047FA50) ? elem : NULL;
        FUN_004108c8(casted, 4);
        FUN_00471070(str1, D_004BC7C0, tmp1);
        FUN_00471070(str2, D_004BC7C0, tmp2);
        FUN_003b6c28(self, 9, str1, str2);
        if (str2[0] != 0) {
            if ((u32)(str2[3] - str2[0]) < 0x101) FUN_0046fcf0((void*)str2[0]);
            else FUN_002bd1a8((void*)str2[0]);
        }
        if (str1[0] != 0) {
            if ((u32)(str1[3] - str1[0]) < 0x101) FUN_0046fcf0((void*)str1[0]);
            else FUN_002bd1a8((void*)str1[0]);
        }
        return;
    }
    if (FUN_0045d41c(name, D_004BC9D0) == 0) {
        FUN_003b6c20(self, 7);
        FUN_003b5bd8(self, D_004BC990);
        FUN_00471070(str1, D_004BC9A0, tmp1);
        void* elem = FUN_003ce150(self->m_pagesBegin[self->m_activePage], str1);
        if (str1[0] != 0) {
            if ((u32)(str1[3] - str1[0]) < 0x101) FUN_0046fcf0((void*)str1[0]);
            else FUN_002bd1a8((void*)str1[0]);
        }
        if (elem == NULL) return;
        typedef s32 (*DynCastFn)(void*, void*);
        if (((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047FA50) == 0) return;
        void* casted = ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047FA50) ? elem : NULL;
        FUN_004108c8(casted, 4);
        FUN_00471070(str1, D_004BC7C0, tmp1);
        FUN_00471070(str2, D_004BC7C0, tmp2);
        FUN_003b6c28(self, 0x19, str1, str2);
        if (str2[0] != 0) {
            if ((u32)(str2[3] - str2[0]) < 0x101) FUN_0046fcf0((void*)str2[0]);
            else FUN_002bd1a8((void*)str2[0]);
        }
        if (str1[0] != 0) {
            if ((u32)(str1[3] - str1[0]) < 0x101) FUN_0046fcf0((void*)str1[0]);
            else FUN_002bd1a8((void*)str1[0]);
        }
        FUN_00471070(str1, D_004BC9E8, tmp1);
        FUN_00471070(str2, D_004BC7C0, tmp2);
        FUN_003b6c28(self, 3, str1, str2);
        if (str2[0] != 0) {
            if ((u32)(str2[3] - str2[0]) < 0x101) FUN_0046fcf0((void*)str2[0]);
            else FUN_002bd1a8((void*)str2[0]);
        }
        if (str1[0] != 0) {
            if ((u32)(str1[3] - str1[0]) < 0x101) FUN_0046fcf0((void*)str1[0]);
            else FUN_002bd1a8((void*)str1[0]);
        }
        return;
    }
    void* page = FUN_003b5a48(self, name, &idx);
    if (page == NULL) {
        u32 i = 0;
        if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
            do {
                void* p = self->m_pagesBegin[i];
                if (FUN_00461b00(*(const char**)p, name) == 0) {
                    idx = (s32)i;
                    page = p;
                }
                i++;
            } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
        }
        if (page == NULL) {
            self->m_activePage = -1;
            return;
        }
    }
    self->m_activePage = (s8)idx;
    FUN_003ce330(page);
    FUN_003ce260(page);
    if (self->m_unk28 == 0) {
        FUN_003b85a0((CMenuManager*)FUN_00471400());
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5bd8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b6218(CMenuManager* self) {
    self->m_unk28 = 1;
    FUN_003b85d8(self);
    FUN_003b6910((CMenuManager*)FUN_00471400(), 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6218);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b6250(CMenuManager* self) {
    self->m_unk2C = 0;
    self->m_unk28 = 0;
    FUN_003b85a0(self);
    void* page = self->m_pagesBegin[self->m_activePage];
    if (FUN_0045d41c(*(const char**)page, D_004BC910) == 0) {
        FUN_003ce330(self->m_pagesBegin[self->m_activePage]);
    }
    FUN_003b6910((CMenuManager*)FUN_00471400(), 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6250);
#endif

s32 FUN_003b62d8(CMenuManager* self) {
    return self->m_unk28;
}

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B62E0);

static inline void PushPage(void**& begin, void**& end, void**& cap, void* page) {
    if (end == cap) {
        s32 one = 1;
        s32 sz = (s32)(end - begin);
        s32* pAdd = &one;
        if (sz != 0) pAdd = &sz;
        u32 bytes = (u32)(sz + *pAdd) * 4;
        void** newBuf;
        if (sz + *pAdd == 0) {
            newBuf = NULL;
            bytes = 0;
        } else if (bytes < 0x101) {
            newBuf = (void**)FUN_0046fc98(bytes);
        } else {
            newBuf = (void**)FUN_002bd148(bytes);
        }
        void** dst;
        if (end == begin) {
            dst = newBuf;
        } else {
            void* p = FUN_0045cebc(newBuf, begin, (s32)end - (s32)begin);
            dst = (void**)((u8*)p + ((s32)end - (s32)begin));
        }
        for (s32 k = one; k != 0; k--, dst++) {
            *dst = page;
        }
        if (begin != NULL) {
            if ((u32)((s32)cap - (s32)begin) < 0x101) FUN_0046fcf0(begin);
            else FUN_002bd1a8(begin);
        }
        begin = newBuf;
        cap = (void**)((u8*)newBuf + bytes);
        end = dst;
    } else {
        if (end != NULL) {
            *end = page;
        }
        end++;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b62f0(CMenuManager* self, const char* name) {
    void* page = FUN_003cd978(FUN_002bd148(0x4C), name);
    PushPage(self->m_pagesBegin, self->m_pagesEnd, self->m_pagesCap, page);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b62f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b6488(CMenuManager* self, const char* a, const char* b) {
    void* page = FUN_003cdae0(FUN_002bd148(0x4C), a, b);
    PushPage(self->m_pagesBegin, self->m_pagesEnd, self->m_pagesCap, page);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6488);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b6628(CMenuManager* self, const char* name) {
    void* page = FUN_003cd978(FUN_002bd148(0x4C), name);
    PushPage(self->m_mpPagesBegin, self->m_mpPagesEnd, self->m_mpPagesCap, page);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6628);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b67c0(CMenuManager* self) {
    if (self->m_bTxdLoaded == 0) {
        FUN_003a5b40();
        s32 slot = FUN_003a5830(D_004BC9F8);
        if (slot == -1) {
            slot = FUN_003a57c8(D_004BC9F8);
        }
        if (D_0048F4F8 == 0) {
            FUN_00471458();
        }
        void* dict = FUN_00241a18(D_0048F4F8);
        FUN_0021fa38(dict, self->m_txdSlot, 0x100000, 0);
        FUN_003a5f60(dict, slot);
        self->m_bTxdLoaded = 1;
        FUN_003a5b98(slot);
        FUN_003a5b68();
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b67c0);
#endif

void FUN_003b6890(CMenuManager* self) {
    if (self->m_bTxdLoaded != 0) {
        s32 slot = FUN_003a5830(D_004BC9F8);
        if (slot != -1) {
            self->m_bTxdLoaded = 0;
            FUN_003a5da8(slot);
            FUN_003a5988(slot, 0, 0);
        }
    }
}

void FUN_003b68f8(CMenuManager* self, s32 val) {
    self->m_txdSlot = val;
}

s32 FUN_003b6900(CMenuManager* self) {
    return self->m_unk3C;
}

void FUN_003b6908(CMenuManager* self, s32 val) {
    self->m_unk3C = val;
}

void FUN_003b6910(CMenuManager* self, s32 val) {
    self->m_unk4C = val;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b6918(CMenuManager* self, const char* text, s32 fade) {
    u8 rect1[16];
    u8 col1[16];
    u8 rect2[16];
    u8 col2[16];
    if (FUN_0021cd20(0, 0, 0, 0, 0, 0, (fade != 0) ? 0xFF : 0) != 0) {
        FUN_003dfc50();
        FUN_0019b118();
        FUN_002bf1d8(0.0f, 0.0f, 640.0f, 448.0f, rect1);
        FUN_003287d8(col1, 0xFF, 0xFF, 0xFF, 0xFF);
        if (fade != 0) {
            FUN_002bf1d8(0.0f, 0.0f, 640.0f, 448.0f, rect2);
            FUN_003287d8(col2, 0, 0, 0, 0xFF);
            FUN_003e0b10(rect2, col2, 1);
        }
        FUN_003f4000(1);
        FUN_003f3c30();
        FUN_0017a818(20.0f, 20.0f, 458.0f, 250.0f, rect2);
        FUN_003f4050(rect2);
        FUN_003f41e0(0x12);
        FUN_00470e40(rect2, 0x1E, 0xFF, 0xFF, 0xFF);
        FUN_003f4020(rect2);
        FUN_003f40b0(0.7f);
        if (D_0048A2A0 == NULL) {
            D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
        }
        FUN_003f3d10(FUN_003fb1a8(D_0048A2A0, text), 0, 0);
        FUN_0021dad8(1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6918);
#endif

s32 FUN_003b6b18(CMenuManager* self) {
    return self->m_unk54;
}

void FUN_003b6b20(CMenuManager* self, s32 val) {
    self->m_unk54 = val;
}

void FUN_003b6b28(CMenuManager* self, s32 val) {
    self->m_unk68 = val;
}

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B6B30);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b6b38(CMenuManager* self) {
    FUN_003cf4e0(self->m_masterPage);
    u32 i = 0;
    if ((u32)(self->m_mpPagesEnd - self->m_mpPagesBegin) != 0) {
        do {
            FUN_003cf4e0(self->m_mpPagesBegin[i]);
            i++;
        } while (i < (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin));
    }
    i = 0;
    if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
        do {
            FUN_003cf4e0(self->m_pagesBegin[i]);
            i++;
        } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6b38);
#endif

void FUN_003b6c20(CMenuManager* self, s32 val) {
    self->m_unk78 = val;
}

static inline void SetConfirmActionHelper(CMenuManager* self, s32 op, s32 a, void* b, void* c) {
    s32 str[4];
    u8 tmp[16];
    FUN_00471070(str, D_004BC9A0, tmp);
    void* elem = FUN_003ce150(self->m_pagesBegin[self->m_activePage], str);
    if (str[0] != 0) {
        if ((u32)(str[3] - str[0]) < 0x101) FUN_0046fcf0((void*)str[0]);
        else FUN_002bd1a8((void*)str[0]);
    }
    if (elem != NULL) {
        typedef s32 (*DynCastFn)(void*, void*);
        if (((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047FA50) != 0) {
            void* casted = ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047FA50) ? elem : NULL;
            FUN_004106b0(casted, op, a, b, c);
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b6c28(CMenuManager* self, s32 a, void* b, void* c) {
    SetConfirmActionHelper(self, 4, a, b, c);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6c28);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b6d38(CMenuManager* self, s32 a, void* b, void* c) {
    SetConfirmActionHelper(self, 5, a, b, c);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6d38);
#endif

static inline void FreeString(s32* str) {
    if (str[0] != 0) {
        if ((u32)(str[3] - str[0]) < 0x101) {
            FUN_0046fcf0((void*)str[0]);
        } else {
            FUN_002bd1a8((void*)str[0]);
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b6e48(CMenuManager* self, s32 code, s32 flag) {
    s32 s1[4], s2[4], s3[4], s4[4];
    u8 t1[16], t2[16], t3[16], t4[16], t5[16], t6[16], t7[16], t8[16];
    FUN_003b6c20(self, code);
    void* master = FUN_003b5960(self, D_004BC968);
    FUN_00471070(s1, D_004BC920, t1);
    FUN_003ce1f8(master, s1);
    FreeString(s1);
    FUN_003b5bd8(self, D_004BC8B8);
    FUN_00471070(s1, D_004BC9A0, t1);
    void* elem = FUN_003ce150(self->m_pagesBegin[self->m_activePage], s1);
    FreeString(s1);
    if (elem != NULL) {
        typedef s32 (*DynCastFn)(void*, void*);
        if (((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047FA50) != 0) {
            void* casted = ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047FA50) ? elem : NULL;
            FUN_004108c8(casted, 4);
            void* casted2 = ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047FA50) ? elem : NULL;
            FUN_004108c8(casted2, 5);
            FUN_00471070(s1, D_004BC8A8, t2);
            FUN_00471070(s3, D_004BC7C0, t3);
            FUN_003b6c28(self, 3, s1, s3);
            FreeString(s3);
            FreeString(s1);
            FUN_00471070(s1, D_004BC8A8, t1);
            FUN_00471070(s4, D_004BC7C0, t4);
            FUN_003b6d38(self, 3, s1, s4);
            FreeString(s4);
            FreeString(s1);
            if (D_0048FB90 == NULL) {
                FUN_00473bc0();
            }
            FUN_0017c408(D_0048FB90, *(s64*)D_004BCA08, *(s64*)D_004BCA10);
            if (flag == 0) {
                FUN_00471070(s1, D_004BC7C0, t1);
                FUN_00471070(s2, D_004BC7C0, t7);
                FUN_003b6c28(self, 6, s1, s2);
                FreeString(s2);
                FreeString(s1);
                FUN_00471070(s1, D_004BC7C0, t1);
                FUN_00471070(s2, D_004BC7C0, t8);
                FUN_003b6d38(self, 6, s1, s2);
                FreeString(s2);
                FreeString(s1);
            } else {
                FUN_00471070(s1, D_004BC7C0, t1);
                FUN_00471070(s2, D_004BC7C0, t5);
                FUN_003b6c28(self, 5, s1, s2);
                FreeString(s2);
                FreeString(s1);
                FUN_00471070(s1, D_004BC7C0, t1);
                FUN_00471070(s2, D_004BC7C0, t6);
                FUN_003b6d38(self, 5, s1, s2);
                FreeString(s2);
                FreeString(s1);
            }
        }
    }
    FUN_003b6250(self);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6e48);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b7428(CMenuManager* self) {
    if (self->m_unk58 != 0 && FUN_003b5130(self) != 0) {
        if (self->m_unk5C == 0) {
            self->m_unk58 = 0;
            FUN_003b6890(self);
            FUN_003b4fd8(self);
        } else {
            FUN_003b6890(self);
            FUN_003b6910(self, 1);
        }
    }
    if (self->m_unk60 != 0) {
        if (FUN_003b5130(self) != 0) {
            FUN_003b4b30(self, 0);
        }
        self->m_unk60 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7428);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b74d0(CMenuManager* self) {
    if (self->m_bMpTxdLoaded == 0) {
        if (FUN_003a5830(D_004BC9F8) == -1) {
            FUN_003a57c8(D_004BC9F8);
        }
        void* page = FUN_003cd978(FUN_002bd148(0x4C), D_004BC8F0);
        void* old = self->m_masterPage;
        if (page != old && old != NULL) {
            FUN_003cdc58(old, 3);
        }
        self->m_masterPage = page;
        FUN_003b62f0(self, D_004BCA18);
        FUN_003b62f0(self, D_004BCA20);
        FUN_003b62f0(self, D_004BCA28);
        FUN_003b62f0(self, D_004BCA30);
        FUN_003b62f0(self, D_004BCA38);
        FUN_003b62f0(self, D_004BCA40);
        FUN_003b62f0(self, D_004BCA48);
        FUN_003b62f0(self, D_004BCA58);
        FUN_003b6488(self, D_004BCA60, D_004BCA68);
        FUN_003b6488(self, D_004BCA60, D_004BCA70);
        FUN_003b6488(self, D_004BCA60, D_004BCA78);
        FUN_003b6488(self, D_004BCA60, D_004BCA80);
        FUN_003b6488(self, D_004BCA60, D_004BCA88);
        FUN_003b6488(self, D_004BCA60, D_004BCA90);
        FUN_003b6488(self, D_004BCA60, D_004BCA98);
        FUN_003b6488(self, D_004BCA60, D_004BCAA0);
        FUN_003b6488(self, D_004BCA60, D_004BCAA8);
        FUN_003b6488(self, D_004BCA60, D_004BCAB0);
        FUN_003b6488(self, D_004BCA60, D_004BCAB8);
        FUN_003b6488(self, D_004BCA60, D_004BCAC0);
        FUN_003b6488(self, D_004BCA60, D_004BCAC8);
        FUN_003b6488(self, D_004BCAD8, D_004BCAE0);
        FUN_003b6488(self, D_004BCAD8, D_004BCAE8);
        FUN_003b6488(self, D_004BCAD8, D_004BCAF0);
        FUN_003b6488(self, D_004BCAD8, D_004BCAF8);
        FUN_003b6488(self, D_004BCAD8, D_004BCB00);
        FUN_003b6488(self, D_004BCAD8, D_004BCB08);
        FUN_003b6488(self, D_004BCAD8, D_004BCB10);
        FUN_003b6488(self, D_004BCAD8, D_004BCB18);
        FUN_003b6628(self, D_004BCB28);
        FUN_003b6628(self, D_004BCB30);
        FUN_003b6628(self, D_004BCB38);
        FUN_003b6628(self, D_004BCB40);
        FUN_003b6628(self, D_004BCB48);
        FUN_003b6628(self, D_004BCB50);
        FUN_003b6628(self, D_004BCB58);
        FUN_003b6628(self, D_004BCB60);
        FUN_003b6628(self, D_004BCB68);
        FUN_003b6628(self, D_004BCB78);
        FUN_003b6628(self, D_004BCB80);
        FUN_003b6628(self, D_004BCB90);
        self->m_bMpTxdLoaded = 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b74d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b7860(CMenuManager* self) {
    if (self->m_unk58 == 0) {
        self->m_unk5C = 0;
    } else {
        FUN_003b6910(self, 2);
        self->m_unk5C = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7860);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b7898(CMenuManager* self, s8 val) {
    self->m_activeMpPage = val;
    D_0070F310 = val;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7898);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b78b0(CMenuManager* self) {
    u32 i = 0;
    if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
        do {
            FUN_003cde90(self->m_pagesBegin[i]);
            i++;
        } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b78b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b7938(CMenuManager* self) {
    u8 str1[16];
    u8 str2[16];
    u8* pad = (u8*)FUN_002852a8(0);
    *(u16*)(pad + 0x96) |= 0x200;
    FUN_0021e160(1);
    FUN_0021e170(0, 0, 0, 0);
    FUN_0021e170(0, 0, 0, 0);
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    FUN_002af670(D_0048F3D0, 0);
    FUN_003b4eb0((CMenuManager*)FUN_00471400());
    FUN_003b74d0((CMenuManager*)FUN_00471400());
    FUN_003b78b0((CMenuManager*)FUN_00471400());
    FUN_003b67c0((CMenuManager*)FUN_00471400());
    FUN_003b6b38((CMenuManager*)FUN_00471400());
    if (FUN_003b62d8(self) != 0) {
        FUN_00471070(str1, D_004BC8C8, str2);
        FUN_003ce370(FUN_003b5ba8((CMenuManager*)FUN_00471400()), str1);
    }
    FUN_003ce260(FUN_003b5960((CMenuManager*)FUN_00471400(), D_004BC910));
    for (s32 i = 9; i >= 0; i--) {
        FUN_00284390();
    }
    u8* pad2 = (u8*)FUN_002852a8(0);
    *(u16*)(pad2 + 0x96) &= 0xFDFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7938);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b7aa8(CMenuManager* self, const char* name) {
    if (name != D_004BC7C0) {
        u32 i = 0;
        if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
            do {
                void* page = self->m_pagesBegin[i];
                if (FUN_00461b00(*(const char**)page, name) == 0) {
                    FUN_003b6910(self, 3);
                    self->m_activePage = (s8)i;
                    FUN_003ce330(page);
                    FUN_003ce260(page);
                    if (self->m_unk28 == 0) {
                        FUN_003b85a0((CMenuManager*)FUN_00471400());
                    }
                    return;
                }
                i++;
            } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
        }
    }
    self->m_activePage = -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7aa8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b7ba8(CMenuManager* self, const char* name) {
    u32 i = 0;
    self->m_unk70 = 1;
    FUN_002f4d58();
    FUN_003b6910((CMenuManager*)FUN_00471400(), 0);
    FUN_003b67c0(self);
    if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
        do {
            FUN_003cf4e0(self->m_pagesBegin[i]);
            i++;
        } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
    }
    FUN_003b7aa8(self, name);
    self->m_unk28 = 0;
    self->m_bActive = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7ba8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b7c80(CMenuManager* self, s32 flag) {
    s32 str[4];
    u8 tmp[16];
    const char* pageName = NULL;
    FUN_00471070(str, D_004BCBA0, tmp);
    void* elem = FUN_003ce150(FUN_003b5960((CMenuManager*)FUN_00471400(), D_004BCBB0), str);
    typedef s32 (*DynCastFn)(void*, void*);
    if (flag == 0) {
        FUN_003b7ba8(self, D_004BCBC0);
        for (s32 i = 0x59; i >= 0; i--) {
            FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            FUN_00175198(7, 2);
            FUN_003b8248(self, D_004BCBC0);
            FUN_00175198(7, 1);
            FUN_0021dad8(0);
        }
        s32 st = FUN_00277688(&D_00510480, 0);
        if (st == 1) {
            pageName = D_004BCBB0;
            void* c = (elem != NULL && ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047A7D0) != 0) ? elem : NULL;
            *((u8*)c + 0xED) = 1;
        } else if (st == 0) {
            FreeString(str);
            return;
        } else if (st == 2) {
            pageName = D_004BCBB0;
            void* c = (elem != NULL && ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047A7D0) != 0) ? elem : NULL;
            *((u8*)c + 0xED) = 2;
        } else if (st == 3) {
            pageName = D_004BCBB0;
            void* c = (elem != NULL && ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047A7D0) != 0) ? elem : NULL;
            *((u8*)c + 0xED) = 0;
        }
    } else {
        pageName = D_004BCBD0;
    }
    FUN_002f4858();
    FUN_002f4d58();
    D_0048A674 = 0;
    s32 done = 0;
    if (FUN_003b5130(self) == 0) {
        FUN_003b7ba8(self, pageName);
    }
    do {
        FUN_00284390();
        D_00489F68++;
        if (D_00489F68 > 0x1E || D_0048A674 == 2) {
            s32 st = FUN_00277688(&D_00510480, 0);
            D_00489F68 = 0;
            if (D_00489F6C != st) {
                D_00489F6C = st;
            }
            if (st == 1) {
                pageName = D_004BCBB0;
                void* c = (elem != NULL && ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047A7D0) != 0) ? elem : NULL;
                *((u8*)c + 0xED) = 1;
            } else if (st == 0) {
                pageName = NULL;
                done = 1;
            } else if (st == 2) {
                pageName = D_004BCBB0;
                void* c = (elem != NULL && ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047A7D0) != 0) ? elem : NULL;
                *((u8*)c + 0xED) = 2;
            } else if (st == 3) {
                pageName = D_004BCBB0;
                void* c = (elem != NULL && ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047A7D0) != 0) ? elem : NULL;
                *((u8*)c + 0xED) = 0;
            }
            D_0048A674 = 0;
        }
        FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
        FUN_00175198(7, 2);
        if (D_004CD338 == 0 && D_004CD33C == 0 && D_00489F5C == 0) {
            if ((D_00489F64 == 0 || --D_00489F64 == 0) && pageName != NULL) {
                FUN_003b8248(self, pageName);
            } else {
                FUN_003b8248(self, D_004BCBF8);
            }
            if (D_0048A674 == 2) {
                D_00489F64 = 5;
            }
        } else {
            if (D_004CD33C != 0 || D_004CD338 != 0 || D_00489F5C == 0) {
                D_00489F5C = 1;
                D_00489F60 = 0x46;
            } else {
                D_00489F60--;
                if (D_00489F60 < 1) {
                    D_00489F5C = 0;
                    done = 0;
                    D_0048A674 = 2;
                }
            }
            FUN_003b8698(self, D_004BCBD0, D_004BCBE0, 0);
            FUN_003b8248(self, D_004BCBD0);
        }
        FUN_00175198(7, 1);
        FUN_0021dad8(0);
    } while (D_004CD338 != 0 || D_004CD33C != 0 || D_00489F5C != 0 || (D_0048A674 != 1 && done == 0));
    FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
    FUN_0021dad8(0);
    FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
    FUN_0021dad8(0);
    FUN_002f4d68();
    FUN_002f4d30();
    D_0048A674 = 0;
    FreeString(str);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7c80);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b8248(CMenuManager* self, const char* name) {
    void* page = FUN_003b5960(self, name);
    u32 count = (u32)(self->m_pagesEnd - self->m_pagesBegin);
    if ((count & 0xFF) != 0) {
        s8 idx = self->m_activePage;
        if (idx >= 0 && (u32)idx <= count) {
            void* cur = self->m_pagesBegin[idx];
            if (cur != NULL) {
                if (page != NULL && page != cur) {
                    FUN_003b7aa8(self, name);
                    self->m_unk28 = 0;
                    cur = page;
                }
                if (cur != NULL) {
                    FUN_003cddd0(cur);
                    FUN_003cdf20(cur);
                }
            }
        }
    }
    if (FUN_003b5130(self) != 0) {
        FUN_003b5380(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8248);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b8320(CMenuManager* self) {
    if (self->m_bMpTxdLoaded == 0) {
        if (FUN_003a5830(D_004BC9F8) == -1) {
            FUN_003a57c8(D_004BC9F8);
        }
        FUN_003b6488(self, D_004BCAD8, D_004BCC08);
        FUN_003b6488(self, D_004BCAD8, D_004BCC10);
        FUN_003b6488(self, D_004BCAD8, D_004BCC20);
        FUN_003b6488(self, D_004BCAD8, D_004BCC30);
        self->m_bMpTxdLoaded = 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8320);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b83d8(CMenuManager* self) {
    if (self->m_bTxdLoaded != 0) {
        s32 slot = FUN_003a5830(D_004BC9F8);
        if (slot != -1) {
            self->m_bTxdLoaded = 0;
            FUN_003a5da8(slot);
        }
        FUN_003a5988(slot, 0, 0);
        FUN_003b4eb0(self);
        self->m_bActive = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b83d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b8450(CMenuManager* self) {
    s32 res = FUN_00276bf0(&D_00510480, 0);
    if (res != 0) {
        FUN_003b7aa8(self, D_004BCC40);
    }
    return res != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8450);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b84a0(CMenuManager* self) {
    s32 res = FUN_00276bf0(&D_00510480, 0);
    if (res == 1) {
        FUN_003b7aa8(self, D_004BCC50);
    }
    return res == 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b84a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b84f0(CMenuManager* self, u8 arg) {
    if (FUN_003adee0(arg) == 0) {
        CMenuManager* mgr = (CMenuManager*)FUN_00471400();
        FUN_003b5bd8(mgr, D_004BCC60);
        FUN_003b6250((CMenuManager*)FUN_00471400());
    } else {
        CMenuManager* mgr = (CMenuManager*)FUN_00471400();
        mgr->m_unk58 = 1;
        FUN_003ac960();
        D_00489F24 = 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b84f0);
#endif

s32 FUN_003b8568(CMenuManager* self) {
    FUN_003b5bd8(self, D_004BCC78);
    FUN_003b6250(self);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b85a0(CMenuManager* self) {
    if (self->m_pagesBegin[self->m_activePage] != NULL) {
        FUN_003b85f8(self, self->m_pagesBegin[self->m_activePage]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b85a0);
#endif

void FUN_003b85d8(CMenuManager* self) {
    FUN_003b85f8(self, self->m_masterPage);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b85f8(CMenuManager* self, void* page) {
    s32 idx = *(s32*)((u8*)page + 0x44);
    u32 out;
    if (idx < 0 || (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin) <= (u32)idx) {
        out = (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin);
    } else {
        if (D_0048F3D0 == 0) {
            FUN_00470fa8();
        }
        out = idx;
        if (FUN_002af658(D_0048F3D0) != 0) {
            out = idx + 6;
        }
    }
    FUN_003b7898(self, (s8)out);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b85f8);
#endif

static inline void* FindElementCast(const char* pageName, const char* elemName) {
    char* s1[4];
    char* s2[4];
    u8 tmp[16];
    FUN_00474258(s1);
    FUN_00471070(s2, elemName, tmp);
    char* end1 = s1[1];
    if (s2 != s1) {
        char* dst = s1[0];
        if (s2[0] != s2[1]) {
            char* src = s2[0];
            if (dst == end1) {
            append_rest:
                if (src != s2[1]) {
                    u32 addLen = (u32)(s2[1] - src);
                    u32 curLen = (u32)(s1[1] - s1[0]);
                    if (addLen > 0xFFFFFFFEU || curLen > (u32)(-(s32)addLen - 2)) {
                        FUN_00470f88(s1);
                    }
                    if ((u32)(s1[3] - s1[0] - 1) < curLen + addLen) {
                        u32 maxLen = (addLen <= curLen) ? curLen : addLen;
                        u32 cap = curLen + maxLen + 1;
                        char* newBuf;
                        if (cap == 0) newBuf = NULL;
                        else if (cap < 0x101) newBuf = (char*)FUN_0046fc98(cap);
                        else newBuf = (char*)FUN_002bd148(cap);
                        char* p = newBuf;
                        if (s1[1] != s1[0]) {
                            p = (char*)FUN_0045cebc(newBuf, s1[0], (s32)(s1[1] - s1[0])) + (s1[1] - s1[0]);
                        }
                        if (s2[1] != src) {
                            p = (char*)FUN_0045cebc(p, src, (s32)(s2[1] - src)) + (s2[1] - src);
                        }
                        *p = '\0';
                        if (s1[0] != NULL) {
                            if ((u32)(s1[3] - s1[0]) < 0x101) FUN_0046fcf0(s1[0]);
                            else FUN_002bd1a8(s1[0]);
                        }
                        s1[3] = newBuf + cap;
                        s1[0] = newBuf;
                        s1[1] = p;
                    } else {
                        char* p2 = src + 1;
                        if (s2[1] != p2) {
                            FUN_0045cebc(s1[1] + 1, p2, (s32)(s2[1] - p2));
                        }
                        s1[1][addLen] = '\0';
                        *s1[1] = *src;
                        s1[1] += addLen;
                    }
                    goto done_assign;
                }
            } else {
                while (true) {
                    *dst++ = *src++;
                    if (src == s2[1]) break;
                    if (dst == s1[1]) goto append_rest;
                }
            }
        }
        if (dst != s1[1]) {
            FUN_0045cebc(dst, s1[1], 1);
            s1[1] -= (end1 - dst);
        }
    }
done_assign:
    FreeString((s32*)s2);
    void* elem = FUN_003ce150(FUN_003b5960((CMenuManager*)FUN_00471400(), pageName), s1);
    typedef s32 (*DynCastFn)(void*, void*);
    void* casted = (elem != NULL && ((DynCastFn*)(*(void**)((u8*)elem + 0x28)))[3](elem, &D_0047A7D0) != 0) ? elem : NULL;
    FreeString((s32*)s1);
    return casted;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b8698(CMenuManager* self, const char* pageName, const char* elemName, u8 state) {
    void* elem = FindElementCast(pageName, elemName);
    *((u8*)elem + 0xED) = state;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8698);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u8 FUN_003b89c8(CMenuManager* self, const char* pageName, const char* elemName) {
    void* elem = FindElementCast(pageName, elemName);
    return *((u8*)elem + 0xED);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b89c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b8ce8(void* tex) {
    FUN_003a5ad8(FUN_002615d8());
    if (D_00489F70 == NULL) {
        D_00489F70 = (void**)FUN_003dfb58(FUN_002bd148(4));
    }
    FUN_003dfc10(D_00489F70, FUN_00262c70(tex), D_004BCCB0);
    u32 flags = *(u32*)((u8*)(*D_00489F70) + 0xC);
    FUN_002615e0(tex, (s16)(1 << (flags & 0x1F)));
    FUN_002615f0(tex, (s16)(1 << ((flags >> 6) & 0x1F)));
    FUN_003e0ad0(D_00489F70);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8ce8);
#endif

void FUN_003b8dc0(void) {
}

struct CRectCopy { f32 x0, y0, x1, y1; };
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b8dc8(s32 unused, CRectCopy* rect) {
    CRectCopy r = *rect;
    f32 w = FUN_0044a1e8(r.x0 - r.x1);
    f32 h = FUN_0044a1e8(r.y1 - r.y0);
    FUN_00175408((s32)r.x0, (s32)r.y1, (s32)(-w), (s32)(-h));
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8dc8);
#endif

void FUN_003b8e78(void) {
    FUN_00175408(0, 0, 0x280, 0x1C0);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b8ea0(f32 scale, void* tex, u16* uv, f32* rect, u8* rgba) {
    u8 col[16];
    f32 rectBuf[4];
    f32 half = 0.5f;
    FUN_003287d8(col, rgba[0], rgba[1], rgba[2], rgba[3]);
    FUN_002bf1d8(rect[0], rect[3], rect[2], rect[1], rectBuf);
    if (FUN_003f4010() == 2) {
        rectBuf[2] -= 1.0f;
    }
    f32 u0 = ((f32)(u32)uv[5] + half) / (f32)FUN_002615e8(tex);
    f32 v0 = (f32)(u32)uv[6] / (f32)FUN_002615f8(tex);
    f32 u1 = (((f32)(u32)uv[5] - half) + (f32)((s16)uv[0] + (s16)uv[1] + (s16)uv[2]) / scale) / (f32)FUN_002615e8(tex);
    f32 v1 = (f32)(u32)uv[6] / (f32)FUN_002615f8(tex);
    f32 u2 = ((f32)(u32)uv[5] + half) / (f32)FUN_002615e8(tex);
    f32 v2 = ((f32)(u32)uv[6] + ((f32)(u32)uv[3] - half)) / (f32)FUN_002615f8(tex);
    f32 u3 = (((f32)(u32)uv[5] - half) + (f32)((s16)uv[0] + (s16)uv[1] + (s16)uv[2]) / scale) / (f32)FUN_002615e8(tex);
    f32 v3 = ((f32)(u32)uv[6] + ((f32)(u32)uv[3] - half)) / (f32)FUN_002615f8(tex);
    FUN_003dfce8(u0, v0, u1, v1, u2, v2, u3, v3, rectBuf, col);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8ea0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b9368(void) {
    FUN_003dfdd8();
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b9368);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B9388);

void FUN_003b9390(s32 unused, f32* rect, s32 pad, u8* rgba) {
    u8 rectBuf[16];
    u8 colBuf[16];
    f32 fpad = (f32)pad;
    FUN_002bf1d8(rect[0] - fpad, rect[3] - fpad, rect[2] + fpad, rect[1] + fpad, rectBuf);
    FUN_003287d8(colBuf, rgba[0], rgba[1], rgba[2], rgba[3]);
    FUN_003e0b10(rectBuf, colBuf, 1);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b9418(s32 unused, f32* rect, s32 pad, u8* rgba) {
    u8 rectBuf[16];
    u8 col1[4], col2[4], col3[4], col4[4];
    f32 fpad = (f32)pad;
    f32 one = 1.0f;
    FUN_002bf1d8(rect[0] - fpad, rect[3] - fpad, rect[2] + fpad, (rect[3] - fpad) + 1.0f, rectBuf);
    FUN_003287d8(col1, rgba[0], rgba[1], rgba[2], rgba[3]);
    FUN_003e0b10(rectBuf, col1, 1);
    FUN_002bf1d8(rect[0] - fpad, rect[1] + fpad, rect[2] + fpad, (rect[1] + fpad) - one, rectBuf);
    FUN_003287d8(col2, rgba[0], rgba[1], rgba[2], rgba[3]);
    FUN_003e0b10(rectBuf, col2, 1);
    FUN_002bf1d8(rect[0] - fpad, rect[3] - fpad, (rect[0] - fpad) + one, rect[1] + fpad, rectBuf);
    FUN_003287d8(col3, rgba[0], rgba[1], rgba[2], rgba[3]);
    FUN_003e0b10(rectBuf, col3, 1);
    FUN_002bf1d8(rect[2] + fpad, rect[3] - fpad, (rect[2] + fpad) - one, rect[1] + fpad, rectBuf);
    FUN_003287d8(col4, rgba[0], rgba[1], rgba[2], rgba[3]);
    FUN_003e0b10(rectBuf, col4, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b9418);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b95b0(void) {
    FUN_003f3c30();
    if (FUN_003f4270() == 0) {
        return;
    }
    s32* cb = (s32*)FUN_002bd148(0xC);
    cb[2] = (s32)FUN_003b9890;
    cb[0] = 0;
    cb[1] = (s32)&D_0048FDB8;
    if (cb != NULL) {
        cb[0] = 1;
    }
    s32** cur = D_0051C79C;
    if (cur == D_0051C7A4) {
        s32 one = 1;
        s32 sz = (s32)(cur - D_0051C798);
        s32* pAdd = &one;
        if (sz != 0) pAdd = &sz;
        u32 bytes = (u32)(sz + *pAdd) * 4;
        s32** newBuf;
        if (sz + *pAdd == 0) {
            bytes = 0;
            newBuf = NULL;
        } else if (bytes < 0x101) {
            newBuf = (s32**)FUN_0046fc98(bytes);
        } else {
            newBuf = (s32**)FUN_002bd148(bytes);
        }
        s32** dst = newBuf;
        for (s32** src = D_0051C798; src != cur; src++, dst++) {
            if (dst != NULL) {
                s32* elem = *src;
                *dst = elem;
                if (elem != NULL) *elem += 1;
            }
        }
        if (one == 1) {
            if (dst == NULL) {
                dst = (s32**)4;
            } else {
                *dst = cb;
                if (cb != NULL) *cb += 1;
                dst++;
            }
        } else {
            for (s32 k = one; k != 0; k--, dst++) {
                if (dst != NULL) {
                    *dst = cb;
                    if (cb != NULL) *cb += 1;
                }
            }
        }
        s32** end = D_0051C79C;
        for (s32** p = D_0051C798; p != end; p++) {
            s32* elem = *p;
            if (elem != NULL) {
                *elem -= 1;
                if (*elem == 0) FUN_002bd1a8(elem);
            }
        }
        if (D_0051C798 != NULL) {
            if ((u32)((s32)D_0051C7A4 - (s32)D_0051C798) < 0x101) FUN_0046fcf0(D_0051C798);
            else FUN_002bd1a8(D_0051C798);
        }
        D_0051C7A4 = (s32**)((u8*)newBuf + bytes);
        D_0051C798 = newBuf;
        D_0051C79C = dst;
    } else {
        if (cur != NULL) {
            *cur = cb;
            if (cb != NULL) *cb += 1;
        }
        D_0051C79C = cur + 1;
    }
    if (D_0051C790 != 0) {
        typedef void (*Fn)(s32*, s32);
        (*(Fn*)(cb[1] + 8))(cb, 0);
    }
    if (cb != NULL) {
        *cb -= 1;
        if (*cb == 0) FUN_002bd1a8(cb);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b95b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b9890(s32 mode) {
    s32 slot = FUN_003a5830(D_004BCCB8);
    if ((u32)(mode - 1) < 2) {
        FUN_003a5988(slot, 0, 0);
    } else {
        void* tex = FUN_002bc730(FUN_002bb658(), FUN_003f4250());
        D_0070F314 = (s32)tex;
        FUN_0021fa38(tex, FUN_003f4270(), 0x100000, 0);
        FUN_003a5f60(tex, slot);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b9890);
#endif

void* FUN_003b9938(void* p) {
    return p;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b9940(u8** p) {
    s32 off = 0;
    for (s32 i = 0x59; i >= 0; i--) {
        *(s32*)(off + (s32)(*p) + 0x80) = 0;
        off += 0x84;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b9940);
#endif

void FUN_003b9968(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        FUN_003b9938(&D_0070F318);
    }
}

void FUN_003b9998(void) {
    FUN_003b9968(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B99B8);

} // extern "C"
