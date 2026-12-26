#include "common.h"
#include "CMatrix.h"
#include "CQuaternion.h"
#include "CCamera.h"
#include "CRunningScript.h"
#include "misc_0038e1f8.h"

extern "C" {
extern CVector gHeliWindDamping __asm__("D_007124B0");
extern u32 D_00491CA0;
extern u32 D_00491BC0;
extern u32 D_00491C38;
extern u32 D_00491D18;
extern u32 D_00491D78;
extern s32 ScriptParams[] __asm__("D_0050DEF8");

extern u32 D_00481CD4;
extern u8* TheHud __asm__("D_0048F374");

void FUN_003a30c0();
void* AllocMemory(s32 size) __asm__("FUN_002bd148");
void FreeMemory() __asm__("FUN_002bd1a8");
void FUN_003a36b0();
void FUN_003a3738();
void FUN_003a4088(void* param_1, void* param_2);
void FUN_003a4250(void* param_1, void* param_2);
void FUN_003a4288(void* param_1, s32 param_2);
void CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s16 count, s32* params) __asm__("FUN_00254b90");
void CTheScripts_RemoveScriptMarker(s32 param_1, CRunningScript* script) __asm__("FUN_00256548");
void FUN_0017c438(s32 param_1, f32 x, f32 y, f32 z);
void FUN_0017c4e0();
void ResetTaskRenderFlags() __asm__("FUN_0021fa20");
void FUN_00167d78(u8 param_1);
void FUN_002e0010(void* param_1);
void FUN_002af6c8(void* param_1);
void CHud_SetItemToFlash(u8* param_1, s16 param_2) __asm__("FUN_0031f3f0");
void CHud_Alloc() __asm__("FUN_00470cf8");
void FUN_002e01b0(void* param_1, s32 param_2);
void CMatrix_DeletingDtor(void* param_1, u32 param_2) __asm__("FUN_00403820");
void Set2DScaleTranslate(f32 a, f32 b, f32 c, f32 d, CMatrix* m) __asm__("FUN_00403848");

void FUN_00403738(void* param_1, u32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        gHeliWindDamping.x = 0.995f;
        gHeliWindDamping.y = 0.995f;
        gHeliWindDamping.z = 1.0f;
    }
}

void FUN_00403778(void) {
    FUN_00403738((void*)1, 0xFFFF);
}

void* FUN_00403798(void** param_1, void* param_2, u16 param_3) {
    *param_1 = param_2;
    for (s32 i = 0; i < (s32)param_3; i++) {
        *(s16*)((u8*)(*param_1) + i * 0x10 + 0xC) = (s16)((i + 1) % (s32)param_3);
    }
    return param_1;
}

CMatrix* FUN_004037e8(CMatrix* m) {
    m->up.x = 0.0f;
    m->right.x = 1.0f;
    m->at.x = 0.0f;
    m->right.y = 0.0f;
    m->up.y = 1.0f;
    m->at.y = 0.0f;
    m->right.z = 0.0f;
    m->up.z = 0.0f;
    m->at.z = 1.0f;
    return m;
}

void FUN_00403820(void* param_1, u32 param_2) {
    if (param_2 & 1) {
        FreeMemory();
    }
}

__asm__(".balign 8\n");
void FUN_00403848(f32 a, f32 b, f32 c, f32 d, CMatrix* m) {
    m->right.x = a;
    m->at.x = b;
    m->up.y = c;
    m->at.y = d;
    m->up.x = 0.0f;
    m->right.y = 0.0f;
    m->right.z = 0.0f;
    m->up.z = 0.0f;
    m->at.z = 1.0f;
}

void* FUN_00403878(void* param_1) {
    FUN_003a30c0();
    *(u32*)((u8*)param_1 + 4) = (u32)&D_00491CA0;
    return param_1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004038b0);

void* FUN_00404008(void* param_1, void* param_2);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_00403930(void* param_1) {
    FUN_003a36b0();
    *(u32*)((u8*)param_1 + 0x84) = (u32)&D_00491C38;
    *(void**)((u8*)param_1 + 0x88) = FUN_00404008(AllocMemory(0x190), param_1);
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403930);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403980);

void FUN_00403a20(void) {
    FUN_003a3738();
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403a40);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403a70);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403bb0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403c38);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403dc0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403e50);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403ea0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00403f58(void* param_1, void* param_2) {
    u8* p = *(u8**)((u8*)param_2 + 4);
    u8 flags = *p++;
    *(u8**)((u8*)param_2 + 4) = p + 3;
    if (flags & 1) {
        FUN_003a4088(param_1, param_2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403f58);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00403f98);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_00404008(void* param_1, void* param_2) {
    FUN_003a4250(param_1, param_2);
    *(s32*)((u8*)param_1 + 0x17C) = 4;
    *(u32*)((u8*)param_1 + 0x5C) = (u32)&D_00491BC0;
    *(s32*)((u8*)param_1 + 0x180) = 0;
    *(s32*)((u8*)param_1 + 0x184) = 0;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404008);
#endif

void FUN_00404050(void* param_1, s32 param_2) {
    *(u32*)((u8*)param_1 + 0x5C) = (u32)&D_00491BC0;
    FUN_003a4288(param_1, param_2);
}

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404078);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404170);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404be0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_00404CD8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404ce8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404d70);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00404e10);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_00404F68);

void FUN_00405210(CQuaternion* dst, const CQuaternion* src);

void FUN_00404f80(CQuaternion* q, f32 s) {
    q->x *= s;
    q->y *= s;
    q->z *= s;
    q->w *= s;
}

CQuaternion* FUN_00404fb8(CQuaternion* dst, const CQuaternion* src) {
    FUN_00405210(dst, src);
    return dst;
}

f32 FUN_00404fe0(const CQuaternion* q) {
    return q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w;
}

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405010);

CQuaternion* FUN_004050a8(CQuaternion* dst, const CQuaternion* src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
    dst->w += src->w;
    return dst;
}

CQuaternion* FUN_004050f0(CQuaternion* dst, const CQuaternion* src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
    dst->w -= src->w;
    return dst;
}

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_00405138);

f32 FUN_00405140(const CQuaternion* a, const CQuaternion* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
}

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405180);

void FUN_00405210(CQuaternion* dst, const CQuaternion* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_00405238);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004053b0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004054d0);

s32 FUN_00405620(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CTheScripts_RemoveScriptMarker(ScriptParams[0], script);
    return 0;
}

s32 FUN_00405670(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    CHud_SetItemToFlash(TheHud, (s16)ScriptParams[0]);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_004056d0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] != 0) {
        D_00481CD4 = 1;
    } else {
        D_00481CD4 = 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004056d0);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405728);

s32 FUN_004057a8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    FUN_0017c438(0, *(f32*)&ScriptParams[0], *(f32*)&ScriptParams[1], *(f32*)&ScriptParams[2]);
    return 0;
}

s32 FUN_00405800(void) {
    FUN_0017c4e0();
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405820);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405958);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004059f0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405a58);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405b18);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405b98);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405c18);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405e10);

s32 FUN_00405f18(void) {
    ResetTaskRenderFlags();
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405f38);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00405fa8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004060a8);

s32 FUN_004061f8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CTheScripts_RemoveScriptMarker(ScriptParams[0], script);
    return 0;
}

s32 FUN_00406248(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    FUN_00167d78((u8)ScriptParams[0]);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_00406288(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    *(s32*)(TheHud + 0x2C20) = ScriptParams[0];
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406288);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004062e8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406350);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004063b8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004064a0);

s32 FUN_00406518(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    TheCamera.Cams[TheCamera.ActiveCam].m_fUnk80 = *(f32*)&ScriptParams[0];
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406570);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004065e0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406650);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004066c0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406740);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_00406838(void* param_1) {
    FUN_002e0010(param_1);
    *(u32*)((u8*)param_1 + 0x84) = (u32)&D_00491D18;
    u8* sub = (u8*)param_1 + 0x88;
    FUN_002af6c8(sub);
    sub[1] = 0;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406838);
#endif

void FUN_00406888(void* param_1, s32 param_2) {
    *(u32*)((u8*)param_1 + 0x84) = (u32)&D_00491D78;
    ResetScriptHandleState(param_1);
    FUN_002e01b0(param_1, param_2);
}

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_004068d0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_00406908);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406a58);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406ab8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406ac8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406b30);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406b90);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406bf8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406c58);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406cc0);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406d20);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406d88);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406e18);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406e88);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", FUN_00406ef8);

INCLUDE_ASM("asm/nonmatchings/misc_00403738", func_004070C0);

}
