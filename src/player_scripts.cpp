#include "common.h"
#include "CCollision.h"
#include "CPtrList.h"
#include "CRunningScript.h"
#include "CVector.h"
#include "ScriptParam.h"

static inline f32 Fabs(f32 x) {
    return __builtin_fabsf(x);
}

#ifdef NON_MATCHING
f32 CCollision::DistToLine(const CVector* l0, const CVector* l1, const CVector* point) {
    f32 lensq = (*l1 - *l0).MagnitudeSqr();
    f32 dot = DotProduct(*point - *l0, *l1 - *l0);
    if (dot <= 0.0f) {
        return (*point - *l0).Magnitude();
    }
    if (dot >= lensq) {
        return (*point - *l1).Magnitude();
    }
    f32 distSqr = (*point - *l0).MagnitudeSqr() - dot * dot / lensq;
    if (distSqr <= 0.0f) {
        return 0.0f;
    }
    return CVectorSqrt(distSqr);
}
#endif

extern "C" {
    extern u8 D_004DC898;
    extern u8 D_004DC8A0;
    extern char D_0049AF28[];
    extern char D_0049AF48[];
    extern u8 D_0072A590[];
    extern u8 D_00711E50[];
    extern tUsedObject D_0072A990[];
    extern ScriptParam D_0050DEF8[];
    extern s32 D_004CD10C;
    extern void** D_00486518;
    extern u8* D_0048741C;
    extern void* D_0048F4F8;

    void FUN_00254b90(CRunningScript* script, u32* pIp, s16 count, void* params);
    void FUN_00254f70(CRunningScript* script, u32* pIp, s16 count);
    void FUN_003cb900(s32 modelId, s32 flags, void* arg);
    void FUN_003cb9a0(s32 slot, const char* name, s32 flags);
    s32 FUN_003cbad0(s32 slot);
    s32 FUN_003cbcf8(void);
    void FUN_003cbf08(s32 model);
    void FUN_003cbf60(s32 model);
    void FUN_003cbf88(s32 model);
    void FUN_003cbfe0(s32 model);
    void FUN_003cc158(s32 model, u16 nextID);
    s32 FUN_001a7c50(const char* name, s32* outModelId);
    void FUN_003da510(CVectorPad* out, void* base, s16 idx);
    s32 FUN_003da5e8(void* base, s16 node, s32 dir, u16* outNode);
    s32 FUN_003cba78(s32 model);
    s32 FUN_00241a80(void* worldStream, s32 model, s32 arg);
    void FUN_00471458(void);
    s32 FUN_002419f8(void* p);

    void FUN_00288b08(CColModel* self);
    void FUN_00288b98(void* self);
    void FUN_00288bd0(CColModel* self, void* linkPtr);
    void* FUN_00288c00(void* self);
    void FUN_002e5e88(void* a, s32 b, s32 c);
    void FUN_002e5f50(void* a, s32 b);
    void FUN_00472d40(void* node);
    void FUN_00472d60(void* head, void* node);
    void* FUN_00472d80(void* list, CColModel* const* item);
    void FUN_00472de0(void* list, void* node);
    void FUN_002f4d30(void);
    void FUN_002f4960(void);
    void FUN_003cba50(s32 a);
    void* FUN_002f4ea8(void);
    void FUN_00128d38(s32 arg0, s32 arg1);

#ifdef NON_MATCHING
    void FUN_00128d38(s32 arg0, s32 arg1) {
        if (arg1 == 0xFFFF && arg0 != 0) {
            u8* base = D_0072A590;
            D_004DC898 = 0x30;
            D_004DC8A0 = 0x31;
            *(char**)(base + 0xC4) = D_0049AF48;
            *(char**)(base + 0xC0) = D_0049AF28;
        }
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00128d38);
#endif

    void FUN_00128d88(void) {
        FUN_00128d38(1, 0xFFFF);
    }

    INCLUDE_ASM("asm/nonmatchings/player_scripts", func_00128DA8);

#ifdef NON_MATCHING
    // CCollision::CalculateTrianglePlanes — logic-verified against ee-gcc2.95.3 (extra move v1, a0 only)
    void FUN_00128db0(CColModel* model) {
        if (model->m_nNumTriangles == 0) {
            return;
        }
        void* lptr;
        if (model->m_pTrianglePlanes != NULL) {
            lptr = FUN_00288c00(model);
            FUN_00472d40(lptr);
            FUN_00472d60(D_00711E50, lptr);
        } else {
            lptr = FUN_00472d80(D_00711E50, &model);
            if (lptr == NULL) {
                void* tailPrev = *(void**)(D_00711E50 + 0x10);
                FUN_00288b98(*(void**)tailPrev);
                FUN_002e5f50(tailPrev, 0);
                FUN_00472de0(D_00711E50, tailPrev);
                lptr = FUN_00472d80(D_00711E50, &model);
            }
            FUN_002e5e88(lptr, 0, 1);
            FUN_00288b08(model);
            FUN_00288bd0(model, lptr);
        }
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00128db0);
#endif

    void FUN_00128e90(void* param_1) {
        if (*(s32*)((u8*)param_1 + 0x50) != 0) {
            void* p = FUN_00288c00(param_1);
            FUN_002e5f50(p, 0);
            FUN_00472de0(&D_00711E50, p);
            FUN_00288b98(param_1);
        }
    }

    __asm__(".balign 8\n");

#ifdef NON_MATCHING
    void FUN_00128ef8(void) {
        CPtrNodeDoubleLink* node = *(CPtrNodeDoubleLink**)(D_00711E50 + 0x10);
        while ((void*)node != (void*)D_00711E50) {
            FUN_00128e90(node->pItem);
            node = *(CPtrNodeDoubleLink**)(D_00711E50 + 0x10);
        }
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00128ef8);
#endif

    INCLUDE_ASM("asm/nonmatchings/player_scripts", func_00128F58);

    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00128f60);

    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00129150);

    INCLUDE_ASM("asm/nonmatchings/player_scripts", func_00129D68);

    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00129d70);

#ifdef NON_MATCHING
    // CCollision::DistToLine — logic-verified against SLUS_215.90
    f32 FUN_00129ef0(const CVector* l0, const CVector* l1, const CVector* point) {
        return CCollision::DistToLine(l0, l1, point);
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_00129ef0);
#endif

    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012a038);

    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012a278);

#ifdef NON_MATCHING
    s32 FUN_0012a6e0(f32* param_1, f32* param_2) {
        if ((((*param_1 <= *param_2) || (param_1[1] <= param_2[1])) ||
             (param_2[4] <= *param_1)) || (param_2[5] <= param_1[1])) {
            return 0;
        }
        f32 max = param_1[6];
        f32 min = param_1[2];
        if (!(param_1[2] < param_1[6])) {
            max = param_1[2];
            min = param_1[6];
        }
        if (param_2[6] < min) {
            return 0;
        }
        if (max < param_2[2]) {
            return 0;
        }
        return 1;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012a6e0);
#endif

    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012a798);

    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012ae48);

    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012b238);

#ifdef NON_MATCHING
    f32 FUN_0012b758(u8* param_1, u16 param_2, u16 param_3) {
        u8* base = (u8*)FUN_002f4ea8();
        u8 count = *(u8*)(base + *(s16*)(param_1 + 4) * 0x1A0 + 0x187);
        if (((s16)param_2 / (s32)count == (s16)param_3 / (s32)count) ||
            ((s16)param_2 % (s32)count == (s16)param_3 % (s32)count)) {
            return 1.0f;
        }
        return 1.41f;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012b758);
#endif

#ifdef NON_MATCHING
    f32 FUN_0012b800(u8* param_1, u16 param_2, u16 param_3) {
        u8* base = (u8*)FUN_002f4ea8();
        u8 count = *(u8*)(base + *(s16*)(param_1 + 4) * 0x1A0 + 0x187);
        return Fabs((f32)((s16)param_2 / (s32)count - (s16)param_3 / (s32)count)) +
               Fabs((f32)((s16)param_2 % (s32)count - (s16)param_3 % (s32)count));
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012b800);
#endif

    struct CNavNeighbor {
        u16 m_nNode;
        u16 m_nPad;
        f32 m_fCost;
    };

    struct CNavGridContext {
        u32 m_nPad00;
        s16 m_nGridIndex;
    };

#ifdef NON_MATCHING
    void FUN_0012b8b0(CNavGridContext* ctx, s16 node, s32* outCount, CNavNeighbor* outNeighbors, s32* outFlag) {
        u8* base = (u8*)FUN_002f4ea8() + ctx->m_nGridIndex * 0x1A0;
        *outFlag = 0;
        *outCount = 0;
        for (s32 i = 0; i < 8; i++) {
            u16 neighborNode;
            if (FUN_003da5e8(base, node, i, &neighborNode) != 0) {
                outNeighbors[*outCount].m_fCost = (i == 0 || i == 2 || i == 4 || i == 6) ? 1.0f : 1.41f;
                outNeighbors[*outCount].m_nNode = neighborNode;
                (*outCount)++;
            }
        }
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012b8b0);
#endif

    void FUN_0012ba28(u8* param_1, u16 param_2, u16 param_3, CVectorPad* param_4, CVectorPad* param_5) {
        u8* base = (u8*)FUN_002f4ea8() + *(s16*)(param_1 + 4) * 0x1A0;
        CVectorPad tmp;
        FUN_003da510(&tmp, base, (s16)param_2);
        param_4->x = tmp.x;
        param_4->y = tmp.y;
        param_4->z = tmp.z;
        param_4->pad = tmp.pad;
        FUN_003da510(&tmp, base, (s16)param_3);
        param_5->x = tmp.x;
        param_5->y = tmp.y;
        param_5->z = tmp.z;
        param_5->pad = tmp.pad;
    }

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (v0/v1 register & branch scheduling diff only)
    s32 FUN_0012baf8(CRunningScript* script) {
        FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
        D_0050DEF8[0].i--;
        s32 offset;
        FUN_00254b90(script, &script->m_nIp, 1, &offset);
        char* str;
        if (offset == 0) {
            str = NULL;
        } else {
            str = (char*)(D_0048741C + offset);
        }
        if (*str != '\0') {
            u8 i = 0;
            do {
                u8 c = (u8)str[i];
                if ((u8)(c - 'A') < 26) {
                    str[i] = c + 0x20;
                }
                i++;
            } while (str[i] != '\0');
        }
        if (script->m_bIsMissionScript != 0) {
            FUN_003cb9a0(D_0050DEF8[0].i, str, 6);
        } else {
            FUN_003cb9a0(D_0050DEF8[0].i, str, 0x84);
        }
        return 0;
    }
#else
    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012baf8);
#endif

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (UpdateCompareFlag movn/beqz diff only)
    s32 FUN_0012bbe8(CRunningScript* script) {
        FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
        s32 loaded = FUN_003cbad0(--D_0050DEF8[0].i);
        script->UpdateCompareFlag(loaded != 0);
        return 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012bbe8);
#endif

    s32 FUN_0012bcb0(CRunningScript* script) {
        FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
        s32 model = D_0050DEF8[0].i;
        if (model < 0) {
            model = D_0072A990[-model].index;
        }
        if (script->m_bIsMissionScript != 0) {
            FUN_003cb900(model, 0x16, script->m_abScriptName);
        } else {
            FUN_003cb900(model, 0x94, script->m_abScriptName);
        }
        FUN_003cc158(model, *(u16*)((u8*)script + 8));
        if (model == 0x16A) {
            FUN_003cb900(0x16E, 0x16, script->m_abScriptName);
        }
        return 0;
    }

    s32 FUN_0012bd80(CRunningScript* script) {
        s32 model = -1;
        s32 offset;
        FUN_00254b90(script, &script->m_nIp, 1, &offset);
        char* name;
        if (offset == 0) {
            name = NULL;
        } else {
            name = (char*)(D_0048741C + offset);
        }
        FUN_001a7c50(name, &model);
        if (script->m_bIsMissionScript != 0) {
            FUN_003cb900(model, 0x16, script->m_abScriptName);
        } else {
            FUN_003cb900(model, 0x94, script->m_abScriptName);
        }
        FUN_003cc158(model, *(u16*)((u8*)script + 8));
        if (model == 0x16A) {
            FUN_003cb900(0x16E, 0x16, script->m_abScriptName);
        }
        D_0050DEF8[0].i = model;
        FUN_00254f70(script, &script->m_nIp, 1);
        return 0;
    }

    __asm__(".balign 8\n");
#ifdef NON_MATCHING
    // COMMAND_HAS_MODEL_LOADED
    s32 FUN_0012be70(CRunningScript* script) {
        FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
        s32 model = D_0050DEF8[0].i;
        if (model < 0) {
            model = D_0072A990[-model].index;
        }
        bool loaded = false;
        if (FUN_003cba78(model) != 0) {
            loaded = true;
        } else {
            if (D_0048F4F8 == NULL) {
                FUN_00471458();
            }
            if (*(s32*)((u8*)D_0048F4F8 + 0x1C) != 0) {
                if (D_0048F4F8 == NULL) {
                    FUN_00471458();
                }
                loaded = (FUN_00241a80(D_0048F4F8, model, 0) != 0);
            }
        }
        script->UpdateCompareFlag(loaded);
        return 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012be70);
#endif

    s32 FUN_0012bfc0(void) {
        FUN_002f4d30();
        FUN_003cba50(0);
        FUN_002f4960();
        return 0;
    }

    s32 FUN_0012bff0(CRunningScript* script) {
        FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
        s32 model = D_0050DEF8[0].i;
        if (model < 0) {
            model = D_0072A990[-model].index;
        }
        if (script->m_bIsMissionScript != 0) {
            FUN_003cbf08(model);
        } else {
            FUN_003cbf88(model);
        }
        FUN_003cc158(model, 0);
        return 0;
    }

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (v0 vs v1 register diff only)
    s32 FUN_0012c088(CRunningScript* script) {
        FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
        s32 model = --D_0050DEF8[0].i;
        if (script->m_bIsMissionScript != 0) {
            FUN_003cbf60(model);
        } else {
            FUN_003cbfe0(model);
        }
        return 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012c088);
#endif

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (movn vs beqz/xori diff in UpdateCompareFlag only)
    s32 FUN_0012c0f8(CRunningScript* script) {
        FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
        s32 idx = D_0050DEF8[0].i;
        void* mi = (idx < D_004CD10C) ? D_00486518[idx] : NULL;
        script->UpdateCompareFlag(mi != NULL);
        return 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012c0f8);
#endif

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (UpdateCompareFlag addiu vs li/addu diff only)
    s32 FUN_0012c1e0(CRunningScript* script) {
        if (D_0048F4F8 == NULL) {
            FUN_00471458();
        }
        if (FUN_002419f8(D_0048F4F8) == 0 || FUN_003cbcf8() >= 6) {
            script->UpdateCompareFlag(true);
        } else {
            script->UpdateCompareFlag(false);
        }
        return 0;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/player_scripts", FUN_0012c1e0);
#endif
}
