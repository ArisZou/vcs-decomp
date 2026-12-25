#include "common.h"
#include "CRect.h"

extern "C" {
void* OpenBufferedFile() __asm__("FUN_00272510");
u32 BufferedFileClose() __asm__("FUN_00272628");
u32 BufferedFileRead(s32 dst, s32 size, s32 count, u32* f) __asm__("FUN_00272670");
void FUN_00178770(int param_1, u32 param_2);
u32 LibcMalloc(s32 size) __asm__("FUN_002bd208");
void LibcFree(void* p) __asm__("FUN_002bd310");
u32 GetMainHeap() __asm__("FUN_002bb658");
void FUN_002bca70(u32 a, u32 b, u32 c, u32 d);
void HeapFree(u32 a, u32 b) __asm__("FUN_002bc9f8");
void SetFilePathPrefix(const char* s) __asm__("FUN_00272860");
u32 BufferedFileSeek(u32 a, u32 b) __asm__("FUN_002727b0");
void InitIopFileSystem(s32 a, s32 b, const char* c, s32 d) __asm__("FUN_0010aff0");
void FUN_00473ce0(void* p);
void FUN_00473d78(void* p, void* q);
s32 FUN_00473cc0(void* p, void* q);
void FUN_00179fd8(s32 a, s32 b);
void FUN_0017c2b0(s32 a, s32 b);
extern u8 D_004A5B50[];
extern u8 D_004A5B78[];
extern u32 D_0048A628;
extern void* ms_pEmpirePool __asm__("D_00487AA8");
extern u32 D_00486118;
extern void* D_0048605C;
extern void* gpEmpireHudList __asm__("D_0048F370");
extern u32 ScriptParams __asm__("D_0050DEF8");
extern u32 D_00488060;
void FUN_0042db40(void* p);
u32 FUN_0024aca0();
u32 PoolList_GetNode(u32 a, u32 b) __asm__("FUN_0024b080");
void FUN_0017a2e0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void FUN_00178038(s32 a);
void FUN_00401ad8(s32 a, void* cb, u32 b);
void RwFrameForAllChildren(void* a, void* cb, s32* b) __asm__("FUN_001b4618");
void FUN_00178930(s32* p, u32 flags);
void FreeMemory(void* p) __asm__("FUN_002bd1a8");
s32 FUN_0017a9c0(s32 a, s32* x, s32* y);
void FUN_0017ab58(void* p);
void FUN_0017bac8(u16* p, u32 val);
void FUN_0017c9b8(void* a, void* b, void* c);
void CEmpireHud_Alloc(void) __asm__("FUN_00470cb0");
void EmpireHudList_LoadTxd(void* p) __asm__("FUN_001067b8");
void FUN_00106908(void* p);
void CRunningScript_CollectParameters(void* a, void* b, s32 c, u32* d) __asm__("FUN_00254b90");
extern u8 D_004E3440[];
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_001767D8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_001767F8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00176818);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176838);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001768a0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176908);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176958);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001769f0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176a10);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176b10);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176b98);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176d20);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176db0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176dd0);

extern "C" {
s32 func_00176E40(void* a, s32* b) {
    return b[1] += 4;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176e50);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176eb8);

extern "C" {
void FUN_00176f18(s32* p) {
    FUN_00178038(p[0x180 / 4]);
    FUN_00178038(p[0x184 / 4]);
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00176f48);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00177860);

extern "C" {
void FUN_00177868(s32 a, s32 b, s32 c) {
    LibcMalloc(b * c);
}
}

extern "C" {
void FUN_00177888(s32 a, void* p) {
    LibcFree(p);
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001778a8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00177900);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00177ac8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00177c98);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00178038);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00178100);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00178168);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001781b0);

extern "C" {
void func_00178230(s32* p, s32 val) {
    if (val == p[5]) {
        D_0048605C = p;
    }
}
}

extern "C" {
void* FUN_00178248(s32* p, u32 b) {
    s32 a = p[6];
    D_0048605C = NULL;
    FUN_00401ad8(a, (void*)func_00178230, b);
    return D_0048605C;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00178288);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001782c8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00178358);

extern "C" {
void func_001783C0(u8* p) {
    *p = 0;
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001783c8);

extern "C" {
void* FUN_001784e0(void* a, s32* b) {
    (*b)++;
    RwFrameForAllChildren(a, (void*)FUN_001784e0, b);
    return a;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00178528);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00178558);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001785a8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00178648);

extern "C" {
s32 FUN_00178690(s32* p) {
    s32* q = (s32*)p[6];
    s32 res = 0;
    if (q != NULL) {
        res = q[2] != 0;
    }
    return res;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_001786B0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001786b8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001786f8);

extern "C" {
void FUN_00178750(int param_1) {
    FUN_00178770(param_1, 0);
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00178770);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_001787E0);

extern "C" {
s32* FUN_001787e8(s32* p, s32 val) {
    for (s32* cur = *(s32**)p[6]; cur != NULL; cur = (s32*)cur[0]) {
        if (*(s16*)((u8*)cur + 0x30) == val) {
            return cur;
        }
    }
    return NULL;
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00178820);

extern "C" {
s32* FUN_00178828(s32* p, u32 mask) {
    for (s32* cur = *(s32**)p[6]; cur != NULL; cur = (s32*)cur[0]) {
        if (cur[2] & mask) {
            return cur;
        }
    }
    return NULL;
}
}

extern "C" {
s32* FUN_00178868(s32** p, u32 mask) {
    for (s32* cur = *p; cur != NULL; cur = (s32*)cur[0]) {
        if (cur[2] & mask) {
            return cur;
        }
    }
    return NULL;
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00178898);

#ifdef NON_MATCHING
extern "C" {
void FUN_001788e8(s32* p, u32 flags) {
    FUN_00178930(p, flags);
    p[9] = 0;
    if (flags & 1) {
        FreeMemory(p);
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001788e8);
#endif

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00178930);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_001789A0);

extern "C" {
void FUN_001789b0(u32 a, u32 b, u32 c) {
    FUN_002bca70(GetMainHeap(), a, c, 1);
}
}

extern "C" {
void FUN_001789f8(u32 a) {
    HeapFree(GetMainHeap(), a);
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00178A28);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00178A50);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00178A60);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00178A70);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00178A80);

extern "C" {
void FUN_001790d0(void) {
    SetFilePathPrefix((const char*)D_004A5B50);
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001790f0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00179180);

extern "C" {
void FUN_00179188(void) {
    OpenBufferedFile();
}
}

extern "C" {
void FUN_001791a8(u32* f, s32 dst, s32 count) {
    BufferedFileRead(dst, 1, count, f);
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_001791D0);

#ifdef NON_MATCHING
extern "C" {
bool FUN_001791d8(u32 a, u32 b) {
    return BufferedFileSeek(a, b) != 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001791d8);
#endif

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_001791F8);

extern "C" {
void FUN_00179208(void) {
    BufferedFileClose();
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00179228);

extern "C" {
void FUN_00179230(void) {
    InitIopFileSystem(2, D_0048A628 ^ 1, (const char*)D_004A5B78, 0);
}
}

extern "C" {
void FUN_00179268(void) {
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00179270);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_001792a0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00179328);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00179330);

#ifdef NON_MATCHING
extern "C" {
u32 FUN_00179410(u8* a, u8* b) {
    s32 count = a[0x10];
    if (count == 0) {
        return 0xFF;
    }
    u32 target = b[0xC];
    u16* arr = *(u16**)(a + 0xC);
    s32 i = 0;
    do {
        if (*arr == target) {
            return i;
        }
        i++;
        arr += 4;
    } while (i < count);
    return 0xFF;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00179410);
#endif

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00179450);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_00179528);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00179530);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00179578);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00179650);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00179708);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_00179b58);

extern "C" {
void FUN_00179fd8(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        s32 i = 100;
        while (i-- != 0) {
        }
    }
}
}

extern "C" {
void FUN_0017a018(void) {
    FUN_00179fd8(1, 0xFFFF);
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_0017A038);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017a080);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017a190);

extern "C" {
void FUN_0017a2b0(s32 a, s32 b, s32 c, u32 d, u32 e, s32 f, s32 g, s32 h) {
    FUN_0017a2e0(a, b, c, (e - d) >> 4, f, g, h);
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017a2e0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017a488);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017a748);

#ifdef NON_MATCHING
extern "C" {
CRect* FUN_0017a7e8(CRect* r) {
    r->left = 1000000.0f;
    r->top = -1000000.0f;
    r->right = -1000000.0f;
    r->bottom = 1000000.0f;
    return r;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017a7e8);
#endif

extern "C" {
CRect* FUN_0017a818(CRect* r, f32 left, f32 bottom, f32 right, f32 top) {
    r->left = left;
    r->bottom = bottom;
    r->right = right;
    r->top = top;
    return r;
}
}

extern "C" {
bool FUN_0017a830(s32* p, s32 val) {
    if (*p == val) {
        return true;
    }
    if (*p == 0) {
        *p = val;
    }
    return false;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017a858);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017a8f0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017a9c0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017aa30);

extern "C" {
void FUN_0017ab10(void* p, u32 flags) {
    FUN_0017ab58(p);
    if (flags & 1) {
        FreeMemory(p);
    }
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017ab58);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_0017AC08);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017ac18);

extern "C" {
void FUN_0017aca8(s32* p) {
    ((u16*)p)[1] = 0xFFFF;
    p[9] &= ~0x200000;
    p[9] &= ~0x400000;
    FUN_0017ab58(p);
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017ace8);

extern "C" {
bool FUN_0017ad48(u16* p, u32 val) {
    u32 h = FUN_0024aca0();
    return PoolList_GetNode(h, *p) == val;
}
}

extern "C" {
bool FUN_0017ad90(u16* p, u32 val) {
    u32 h = FUN_0024aca0();
    return PoolList_GetNode(h, p[1]) == val;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017add8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017ae90);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017af20);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017af80);

#ifdef NON_MATCHING
extern "C" {
bool FUN_0017b038(s32 a, f32 b) {
    return b > 100.0f && a >= 7;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017b038);
#endif

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017b068);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017b1a0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_0017B780);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017b788);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017b800);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017b900);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_0017B9B0);

extern "C" {
u32 FUN_0017b9c0(s32* p) {
    return ((p[9] >> 9) ^ 1) & 1;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017b9d8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017ba38);

extern "C" {
s32 FUN_0017baa0(s32* p) {
    return (p[9] & 0x8000) ? 20 : 1000000;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_0017BAC0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017bac8);

extern "C" {
void FUN_0017bb18(u16* p) {
    u32 h = FUN_0024aca0();
    FUN_0017bac8(p, PoolList_GetNode(h, *p));
}
}

extern "C" {
u32 FUN_0017bb58(u16* p) {
    u32 h = FUN_0024aca0();
    return PoolList_GetNode(h, *p);
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017bb88);

extern "C" {
s32 FUN_0017c1a0(s32 a) {
    s32 x, y;
    if (FUN_0017a9c0(a, &x, &y) != 0) {
        return y;
    }
    return 0;
}
}

extern "C" {
s32 FUN_0017c1d0(s32 a) {
    s32 x, y;
    if (FUN_0017a9c0(a, &x, &y) != 0) {
        return x;
    }
    return 0;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017c200);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_0017C250);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017c258);

extern "C" {
void FUN_0017c2b0(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0)
        FUN_0042db40(D_004E3440);
}
}

extern "C" {
void FUN_0017c2e0(void) {
    FUN_0017c2b0(1, 0xFFFF);
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_0017C300);

extern "C" {
void FUN_0017c328(u16* p, u16 val) {
    p[1] = val;
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_0017C330);

extern "C" {
void FUN_0017c338(void) {
}
}

extern "C" {
void FUN_0017c340(void) {
}
}

extern "C" {
void FUN_0017c348(void) {
}
}

extern "C" {
void FUN_0017c350(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017c358);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017c408);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_0017C420);

extern "C" {
void FUN_0017c430(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017c438);

extern "C" {
void FUN_0017c4e0(void) {
    D_00486118 = 0;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017c4f0);

extern "C" {
void FUN_0017c6b0(s32 a, u32 b) {
}
}

extern "C" {
void FUN_0017c6b8(void) {
    FUN_0017c6b0(1, 0xFFFF);
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", func_0017C6D8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017c700);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017c770);

extern "C" {
void FUN_0017c7f8(u8* p) {
    u64* flags = (u64*)(p + 0x180);
    if (!(*flags & 2)) {
        *flags |= 2;
        FUN_0017c9b8(p + 0x130, p + 0x10, p + 0x40);
    }
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017c840);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017c9b8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017ca38);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017cb40);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017cc68);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017cd50);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017d310);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017d8a8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017de38);

extern "C" {
u32* FUN_0017deb0(u32* p) {
    *p = 0;
    return p;
}
}

extern "C" {
u32* FUN_0017dec0(u32* p) {
    *p = 0;
    return p;
}
}

__asm__(".balign 8\n");
extern "C" {
u32* FUN_0017ded0(u32* p) {
    *p = 0;
    FUN_0017dec0(p + 4);
    return p;
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017df00);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017dfc0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e038);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e0c8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e158);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e1e8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e260);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e2f0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e388);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e418);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e4a8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e538);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e5b0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e640);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e710);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e7b8);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e878);

extern "C" {
s32 FUN_0017e960(void) {
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    EmpireHudList_LoadTxd(gpEmpireHudList);
    return 0;
}
}

extern "C" {
s32 FUN_0017e9a0(void) {
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00106908(gpEmpireHudList);
    return 0;
}
}

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017e9e0);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017ec00);

extern "C" {
s32 FUN_0017ee20(u8* p) {
    CRunningScript_CollectParameters(p, p + 0x10, 1, &ScriptParams);
    D_00488060 = (ScriptParams != 0);
    return 0;
}
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017ee68);

INCLUDE_ASM("asm/nonmatchings/cdrom_loader", FUN_0017eeb8);

extern "C" {
void FUN_0017ef10(void) {
    FUN_00473ce0(ms_pEmpirePool);
}
}

extern "C" {
void FUN_0017ef38(void* p) {
    FUN_00473d78(ms_pEmpirePool, p);
}
}

__asm__(".balign 8\n");
extern "C" {
s32 FUN_0017ef60(void* p) {
    s32 idx = FUN_00473cc0(ms_pEmpirePool, p);
    return idx >= 0 && idx < *(s32*)((u8*)ms_pEmpirePool + 8);
}
}
