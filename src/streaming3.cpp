#include "CStreaming.h"
#include "CPool.h"

extern "C" {
    extern s32 D_004CD10C;
    extern u8** D_00486518;
    extern s32* D_00488C60;
    extern s32* D_00488014;
    extern s32 D_0048A01C;
    extern CStreaming* D_00489FF8;
    extern CPool* D_00487A94;
    extern CPool* D_00487AA4;
    extern CPool* D_00487A98;
    extern void* D_0048F048;
    extern u8 D_0051F420[];
    extern s32 D_006F3CA8[];
    extern f32 D_006F44D0[];

    extern char D_004BDAB0[];
    extern char D_004BDAC0[];
    extern char D_004BDAC8[];
    extern char D_004BDAD8[];
    extern char D_004BDAE8[];
    extern char D_004BDAF0[];
    extern char D_004BDB20[];
    extern char D_004BDB30[];

    void FUN_003c6598(CStreaming* self);
    void FUN_003c65f0(CStreaming* self);
    CStreamingInfo* FUN_003c66b0(CStreaming* self, s32 id);
    s32 FUN_003c66d0(CStreaming* self, s32 id);
    s32 FUN_003c66e0(CStreaming* self, s32 id);
    s32 FUN_003c66f0(CStreaming* self, s32 id);
    s32 FUN_003c6700(CStreaming* self, s32 id);
    s32 FUN_003c6710(CStreaming* self, s32 id);
    s32 FUN_003c6720(CStreaming* self, s32 id);
    s32 FUN_003c6738(CStreaming* self, s32 id);
    void FUN_003c6760(CStreaming* self);
    void FUN_003c6768(CStreaming* self);
    void FUN_003c6778(CStreaming* self);
    void FUN_003c6780(CStreaming* self, s32 model);
    void FUN_003c6890(CStreaming* self, s32 model);
    void FUN_003c68f0(CStreaming* self, s32 model);
    void FUN_003c6ae0(CStreaming* self, s32 model);
    void FUN_003c6c78(CStreaming* self);
    s32 FUN_003c7048(CStreaming* self, s32 bBlocking, s32 bPriority);
    void FUN_003c7c58(CStreaming* self);
    void FUN_003c7ed8(CStreaming* self, s32 model, u32 flags, const char* name);
    void FUN_003c81b0(CStreaming* self, s32 model, const char* name, u32 flags);
    void FUN_003c8618(CStreaming* self, s32 model);
    void FUN_003c89c0(CStreaming* self, void* pos);
    void FUN_003c8a00(CStreaming* self, void* pos);
    s32 FUN_003c8b48(CStreaming* self, s32 txd);
    s32 FUN_003c8bc8(CStreaming* self, s32 animGroup);
    void FUN_003c8ca8(CStreaming* self);
    s32 FUN_003c8f60(CStreaming* self);
    s32 FUN_003c9080(CStreaming* self, s32 idx);

    void FUN_0018fa50(void* ped, s32 arg);
    s32 FUN_001ffa80(void* veh);
    s32 FUN_00225940(void* animMgr, s32 animGroup);
    u8* FUN_0024a430(void);
    void FUN_002b33a0(void* veh);
    u32 FUN_002bbb00(void* heap);
    void FUN_002e5790(u32 size, s32 flag);
    void FUN_00368260(s32* islandPtr, void* pos, void* outZone);
    s32 FUN_003a5e00(s32 txdIndex);
    s32 FUN_003c42c0(void* entity);
    s32 FUN_003c4318(void* entity);
    void FUN_003cd710(void);
    s32 FUN_003e69f0(void* ped);
    u32 FUN_00408058(void);
    s64 FUN_00443bc8(u32 a, s32 b);
    void FUN_0046fe00(s32 arg);
    u8** FUN_00472698(s32 x, s32 y);
    void FUN_0047ebf8(void* list);

    void FUN_003c95d0(CStreaming* self, void* pos);
    void FUN_003c9b08(CStreaming* self);
    s32 FUN_003c9c90(CStreaming* self);
    s32 FUN_003c9de8(CStreaming* self, u32 flags);
    s32 FUN_003c9f10(CStreaming* self, u32 flags);
    void FUN_003ca188(CStreaming* self, u32 size);
    s32 FUN_003caec8(CStreaming* self, void** list, u32 size);
    s32 FUN_003cb010(CStreaming* self, void** list, u32 size);
    void FUN_003cb168(CStreaming* self, void** list);
    void FUN_003cb1d0(CStreaming* self);
    void FUN_003cb2c8(CStreaming* self, f32* pos);
    void FUN_003cb4d0(CStreaming* self);
    s32 FUN_003cb640(CStreaming* self, u32 size);
    void FUN_003cb760(CStreaming* self, u32 size);
    void FUN_003cb7d8(CStreaming* self);
    void FUN_003cb900(s32 model, u32 flags, const char* name);
    s32 FUN_003cba78(s32 model);
    s32 FUN_003cbb20(s32 idx);
    s32 FUN_003cbb48(s32 idx);
    s32 FUN_003cbb70(s32 idx);
    void FUN_003cbd20(void);
    u8 FUN_003cbdc8(s32 model);
    void FUN_003cbeb8(s32 model);
}

static inline u8* GetModelInfo(s32 id) {
    return (id < D_004CD10C) ? D_00486518[id] : NULL;
}

static inline f32 absf(f32 x) {
    return (x < 0.0f) ? -x : x;
}

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003c95d0(CStreaming* self, void* pos) {
    u8 zone[28];
    s16 dayPeds[10];
    s16 nightPeds[10];
    u16 zoneGroup;
    u8 zoneBuf[88];
    s32 i;
    s32 model;
    s32 idx;
    s32* loadedPtr;
    s32* grpTable;
    u32 dayMask;
    u32 nightMask;
    u32 combinedMask;
    s32* gangInfo;

    (void)zone;
    (void)dayPeds;
    (void)nightPeds;
    (void)zoneGroup;

    FUN_00368260(D_00488C60, pos, zoneBuf);
    u16 newGroup = *(u16*)(zoneBuf + 0x46);
    s32* loadedGroup = (s32*)((u8*)self + 0x78);
    if ((u32)newGroup != (u32)*loadedGroup) {
        if (*loadedGroup != -1) {
            loadedPtr = (s32*)((u8*)self + 0x7C);
            for (i = 0; i < 16; i++) {
                *loadedPtr = 0;
                model = D_00488014[*loadedGroup * 16 + i];
                if (model != -1) {
                    FUN_003c6780(self, model);
                    FUN_003c6890(self, model);
                }
                loadedPtr++;
            }
        }
        *loadedGroup = (u32)newGroup;
        for (i = 1; i <= 8; i++) {
            do {
                idx = (s32)((FUN_00443bc8(FUN_00408058(), 16) << 1) >> 32);
            } while (((s32*)((u8*)self + 0x7C))[idx] != 0);
            ((s32*)((u8*)self + 0x7C))[idx] = 1;
            model = D_00488014[*loadedGroup * 16 + idx];
            if (model != -1) {
                FUN_003c7ed8(self, model, 4, D_004BDAB0);
            }
        }
        D_0048A01C = 300;
        *(s32*)((u8*)self + 0x74) = 8;
    }

    if (D_0048A01C < 0) {
        s32* pedLoaded = (s32*)((u8*)self + 0x7C);
        s32 oldModel = -1;
        for (i = 0; i < 16; i++) {
            if (pedLoaded[i] != 0) {
                oldModel = D_00488014[*loadedGroup * 16 + i];
                if (oldModel != -1) {
                    u8* mi = GetModelInfo(oldModel);
                    if (*(s16*)(mi + 0x1C) == 0) {
                        break;
                    }
                }
            }
        }
        if (i != 16 || *(s32*)((u8*)self + 0x74) < 8) {
            do {
                idx = (s32)((FUN_00443bc8(FUN_00408058(), 16) << 1) >> 32);
            } while (pedLoaded[idx] != 0);
            if (*(s32*)((u8*)self + 0x74) == 8) {
                pedLoaded[i] = 0;
            }
            pedLoaded[idx] = 1;
            s32 newModel = D_00488014[*loadedGroup * 16 + idx];
            if (newModel != oldModel) {
                FUN_003c7ed8(self, newModel, 4, D_004BDAC0);
                if (*(s32*)((u8*)self + 0x74) == 8) {
                    FUN_003c6780(self, oldModel);
                    FUN_003c6890(self, oldModel);
                } else {
                    *(s32*)((u8*)self + 0x74) += 1;
                }
                D_0048A01C = 300;
            }
        }
    } else {
        D_0048A01C--;
    }

    if (FUN_003cba78(0xE) == 0) {
        FUN_003c7ed8(self, 0xE, 1, D_004BDAC8);
    }
    if (FUN_003cba78(0x23) == 0) {
        FUN_003c7ed8(self, 0x23, 1, D_004BDAD8);
    }

    s16* dayArr = (s16*)(zoneBuf + 0x1C);
    s16* nightArr = (s16*)(zoneBuf + 0x32);
    dayMask = (dayArr[0] != dayArr[9]) ? 1U : 0U;
    for (i = 1; i < 9; i++) {
        if (dayArr[i] != dayArr[i - 1]) {
            dayMask |= (1U << (i & 0x1F));
        }
    }
    nightMask = (nightArr[0] != nightArr[9]) ? 1U : 0U;
    for (i = 1; i < 9; i++) {
        if (nightArr[i] != nightArr[i - 1]) {
            nightMask |= (1U << (i & 0x1F));
        }
    }

    combinedMask = dayMask | nightMask;
    if (combinedMask != *(u32*)((u8*)self + 0xBC) || dayMask != *(u32*)((u8*)self + 0xC0)) {
        gangInfo = D_006F3CA8;
        for (i = 0; i < 9; i++, gangInfo += 7) {
            u32 bit = 1U << (i & 0x1F);
            if ((combinedMask & bit) == 0) {
                if ((*(u32*)((u8*)self + 0xBC) & bit) != 0) {
                    FUN_003c6780(self, gangInfo[1]);
                    FUN_003c6780(self, gangInfo[2]);
                    FUN_003c6890(self, gangInfo[1]);
                    FUN_003c6890(self, gangInfo[2]);
                    *(u32*)((u8*)self + 0xBC) &= ~bit;
                }
            } else if ((*(u32*)((u8*)self + 0xBC) & bit) == 0) {
                FUN_003c7ed8(self, gangInfo[1], 4, D_004BDAE8);
                FUN_003c7ed8(self, gangInfo[2], 4, D_004BDAE8);
                *(u32*)((u8*)self + 0xBC) |= bit;
            }
            if (gangInfo[0] != -1) {
                if ((dayMask & bit) == 0) {
                    if ((*(u32*)((u8*)self + 0xC0) & bit) != 0) {
                        FUN_003c6780(self, gangInfo[0]);
                        FUN_003c6890(self, gangInfo[0]);
                    }
                } else if ((*(u32*)((u8*)self + 0xC0) & bit) == 0) {
                    FUN_003c7ed8(self, gangInfo[0], 4, D_004BDAF0);
                }
            }
        }
        *(u32*)((u8*)self + 0xC0) = dayMask;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003c95d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003c9b08(CStreaming* self) {
    s32 i;
    s32* loadedGroup = (s32*)((u8*)self + 0x78);
    if (*loadedGroup != -1) {
        s32* pedLoaded = (s32*)((u8*)self + 0x7C);
        for (i = 0; i < 16; i++) {
            pedLoaded[i] = 0;
            s32 model = D_00488014[*loadedGroup * 16 + i];
            if (model != -1) {
                FUN_003c6780(self, model);
                FUN_003c6890(self, model);
            }
        }
    }
    FUN_003c7ed8(self, 0xE, 1, D_004BDAC8);
    FUN_003c7ed8(self, 0x23, 1, D_004BDAD8);
    s32* gangInfo = D_006F3CA8;
    for (i = 0; i < 9; i++, gangInfo += 7) {
        if (gangInfo[1] != -1) {
            FUN_003c6780(self, gangInfo[1]);
            FUN_003c6890(self, gangInfo[1]);
        }
        if (gangInfo[2] != -1) {
            FUN_003c6780(self, gangInfo[2]);
            FUN_003c6890(self, gangInfo[2]);
        }
        if (gangInfo[0] != -1) {
            FUN_003c6780(self, gangInfo[0]);
            FUN_003c6890(self, gangInfo[0]);
        }
    }
    *(s32*)((u8*)self + 0xC0) = 0;
    *loadedGroup = -1;
    *(s32*)((u8*)self + 0xBC) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003c9b08);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003c9c90(CStreaming* self) {
    s32 i;
    s32 loadedGroup = *(s32*)((u8*)self + 0x78);
    if (loadedGroup != -1) {
        s32* pedLoaded = (s32*)((u8*)self + 0x7C);
        for (i = 0; i < 16; i++) {
            s32 model = D_00488014[loadedGroup * 16 + i];
            if (model != -1 && pedLoaded[i] != 0 && FUN_003c6738(self, model) != 0) {
                CStreamingInfo* info = FUN_003c66b0(self, model);
                if ((info->m_flags & 0x83) == 0) {
                    u8* mi = GetModelInfo(model);
                    if (*(s16*)(mi + 0x1C) == 0) {
                        FUN_003c8618(self, model);
                        pedLoaded[i] = 0;
                        *(s32*)((u8*)self + 0x74) -= 1;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003c9c90);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003c9de8(CStreaming* self, u32 flags) {
    if (*(s32*)((u8*)self + 0xF4) == 0) {
        CStreamingRequest* sentinel = (CStreamingRequest*)((u8*)self + 0xD8);
        CStreamingRequest* req = sentinel->m_next;
        while (req != sentinel) {
            s32 model = req->m_modelIndex;
            if (model < 0) {
                req = req->m_next;
            } else {
                CStreamingInfo* info = FUN_003c66b0(self, model);
                if ((info->m_flags & flags) == 0) {
                    if (model < self->m_txdOffset) {
                        goto remove;
                    }
                    if (model < self->m_colOffset) {
                        s32 txd = FUN_003c6710(self, model);
                        if (FUN_003c8b48(self, txd) == 0) {
                            goto remove;
                        }
                        req = req->m_next;
                    } else if (model < self->m_animOffset) {
                    remove:
                        FUN_003c8618(self, model);
                        FUN_003c7048(self, 0, 0);
                        return 1;
                    } else {
                        s32 anim = FUN_003c6720(self, model);
                        if (FUN_003c8bc8(self, anim) == 0) {
                            goto remove;
                        }
                        req = req->m_next;
                    }
                } else {
                    req = req->m_next;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003c9de8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003c9f10(CStreaming* self, u32 flags) {
    CStreamingInfo* sentinel = (CStreamingInfo*)((u8*)self + 0xCC);
    CStreamingInfo* info = sentinel->m_next;
    while (info != sentinel) {
        if ((info->m_flags & flags) == 0 && info->m_loadState != 0) {
            s32 model = (s32)(info - self->m_aInfoForModel);
            if (model < self->m_txdOffset) {
                u8* mi = GetModelInfo(model);
                if (*(s16*)(mi + 0x1C) < 1) {
                    FUN_003c8618(self, model);
                    return 1;
                }
            } else if (model < self->m_colOffset) {
                s32 txd = FUN_003c6710(self, model);
                if (FUN_003a5e00(txd) < 1 && FUN_003c8b48(self, txd) == 0) {
                    FUN_003c8618(self, model);
                    return 1;
                }
            } else if (model < self->m_animOffset) {
                FUN_003c8618(self, model);
                return 1;
            } else {
                s32 anim = FUN_003c6720(self, model);
                if (D_0048F048 == NULL) {
                    FUN_0046fe00(0);
                }
                if (FUN_00225940(D_0048F048, anim) < 1 && FUN_003c8bc8(self, anim) == 0) {
                    FUN_003c8618(self, model);
                    return 1;
                }
            }
        }
        info = info->m_next;
    }

    if (self->m_numVehiclesLoaded > 4 && FUN_003c8f60(self) != 0) {
        return 1;
    }
    if (FUN_003c9de8(self, flags) != 0) {
        return 1;
    }

    s32 i = self->m_txdOffset - 1;
    while (i > 0) {
        if (FUN_003c6738(self, i) != 0) {
            CStreamingInfo* iInfo = FUN_003c66b0(self, i);
            if ((iInfo->m_flags & flags) == 0) {
                u8* mi = GetModelInfo(i);
                if (*(s16*)(mi + 0x1C) == 0) {
                    FUN_003c8618(self, i);
                    return 1;
                }
            }
        }
        i--;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003c9f10);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003ca188(CStreaming* self, u32 size) {
    s32 models[20];
    s32 pad[12];
    s32 scores[32];
    s32 i;
    s32 j;
    s32 numModels;

    (void)pad;
    FUN_002e5790(size, 0);
    if (size <= FUN_002bbb00(D_0051F420)) {
        return;
    }

    s32 sx = (s32)(D_006F44D0[0x30 / 4] * 0.0125f + 30.0f);
    s32 sy = (s32)(D_006F44D0[0x34 / 4] * 0.0125f + 25.0f);
    if (sx > 49) sx = 49;
    if (sy > 49) sy = 49;
    if (sx < 0) sx = 0;
    if (sy < 0) sy = 0;

    f32 dirX = D_006F44D0[0x10 / 4];
    if (absf(D_006F44D0[0x14 / 4]) < absf(D_006F44D0[0x10 / 4])) {
        s32 minY = sy - 10;
        if (minY < 1) minY = 0;
        s32 maxY = sy + 10;
        if (maxY >= 49) maxY = 49;
        s32 startX, endX, stepX;
        if (dirX > 0.0f) {
            startX = sx - 10;
            endX = sx - 2;
            if (startX < 1) startX = 0;
            if (endX < 1) endX = 0;
            stepX = 1;
        } else {
            startX = sx + 10;
            if (startX > 48) startX = 49;
            endX = sx + 2;
            if (endX > 48) endX = 49;
            stepX = -1;
        }
        for (i = startX; i != endX; i += stepX) {
            for (j = minY; j <= maxY; j++) {
                u8** sec = FUN_00472698(i, j);
                if (FUN_003caec8(self, (void**)sec, size) != 0) return;
                if (FUN_003caec8(self, (void**)((u8*)sec + 0x30), size) != 0) return;
                if (FUN_003caec8(self, (void**)((u8*)sec + 0x0C), size) != 0) return;
            }
        }
        while (FUN_003c9c90(self) != 0) {
            FUN_002e5790(size, 0);
            if (size <= FUN_002bbb00(D_0051F420)) return;
        }
        s32 endX2 = sx - 2;
        s32 startX2;
        s32 stepX2;
        if (dirX > 0.0f) {
            if (endX2 < 1) endX2 = 0;
            startX2 = sx + 10;
            if (startX2 > 48) startX2 = 49;
            stepX2 = 1;
        } else {
            startX2 = sx - 10;
            if (startX2 < 1) startX2 = 0;
            endX2 = sx + 2;
            if (endX2 > 48) endX2 = 49;
            stepX2 = -1;
        }
        for (i = startX2; i != endX2; i -= stepX2) {
            for (j = minY; j <= maxY; j++) {
                u8** sec = FUN_00472698(i, j);
                if (FUN_003cb010(self, (void**)sec, size) != 0) return;
                if (FUN_003cb010(self, (void**)((u8*)sec + 0x30), size) != 0) return;
                if (FUN_003cb010(self, (void**)((u8*)sec + 0x0C), size) != 0) return;
            }
        }
        if (FUN_003cb640(self, size) != 0) return;
        for (i = startX2; i != endX2; i -= stepX2) {
            for (j = minY; j <= maxY; j++) {
                u8** sec = FUN_00472698(i, j);
                if (FUN_003caec8(self, (void**)sec, size) != 0) return;
                if (FUN_003caec8(self, (void**)((u8*)sec + 0x30), size) != 0) return;
                if (FUN_003caec8(self, (void**)((u8*)sec + 0x0C), size) != 0) return;
            }
        }
    } else {
        s32 minX = sx - 10;
        if (minX < 1) minX = 0;
        s32 maxX = sx + 10;
        if (maxX >= 49) maxX = 49;
        f32 dirY = D_006F44D0[0x14 / 4];
        s32 startY, endY, stepY;
        if (dirY > 0.0f) {
            startY = sy - 10;
            endY = sy - 2;
            if (startY < 1) startY = 0;
            if (endY < 1) endY = 0;
            stepY = 1;
        } else {
            startY = sy + 10;
            if (startY > 48) startY = 49;
            endY = sy + 2;
            if (endY > 48) endY = 49;
            stepY = -1;
        }
        for (i = startY; i != endY; i += stepY) {
            for (j = minX; j <= maxX; j++) {
                u8** sec = FUN_00472698(j, i);
                if (FUN_003caec8(self, (void**)sec, size) != 0) return;
                if (FUN_003caec8(self, (void**)((u8*)sec + 0x30), size) != 0) return;
                if (FUN_003caec8(self, (void**)((u8*)sec + 0x0C), size) != 0) return;
            }
        }
        while (FUN_003c9c90(self) != 0) {
            FUN_002e5790(size, 0);
            if (size <= FUN_002bbb00(D_0051F420)) return;
        }
        s32 endY2 = sy - 2;
        s32 startY2;
        s32 stepY2;
        if (dirY > 0.0f) {
            if (endY2 < 1) endY2 = 0;
            startY2 = sy + 10;
            if (startY2 > 48) startY2 = 49;
            stepY2 = 1;
        } else {
            startY2 = sy - 10;
            if (startY2 < 1) startY2 = 0;
            endY2 = sy + 2;
            if (endY2 > 48) endY2 = 49;
            stepY2 = -1;
        }
        for (i = startY2; i != endY2; i -= stepY2) {
            for (j = minX; j <= maxX; j++) {
                u8** sec = FUN_00472698(j, i);
                if (FUN_003cb010(self, (void**)sec, size) != 0) return;
                if (FUN_003cb010(self, (void**)((u8*)sec + 0x30), size) != 0) return;
                if (FUN_003cb010(self, (void**)((u8*)sec + 0x0C), size) != 0) return;
            }
        }
        if (FUN_003cb640(self, size) != 0) return;
        for (i = startY2; i != endY2; i -= stepY2) {
            for (j = minX; j <= maxX; j++) {
                u8** sec = FUN_00472698(j, i);
                if (FUN_003caec8(self, (void**)sec, size) != 0) return;
                if (FUN_003caec8(self, (void**)((u8*)sec + 0x30), size) != 0) return;
                if (FUN_003caec8(self, (void**)((u8*)sec + 0x0C), size) != 0) return;
            }
        }
    }

    while (FUN_002bbb00(D_0051F420) < size && FUN_003c9f10(self, 0x83) != 0) {
        FUN_002e5790(size, 0);
    }
    FUN_002e5790(size, 1);
    while (FUN_002bbb00(D_0051F420) < size && FUN_003c9f10(self, 0x83) != 0) {
        FUN_002e5790(size, 0);
    }

    if (FUN_002bbb00(D_0051F420) < size) {
        numModels = 0;
        for (i = 0; i < D_00487A94->m_nSize && numModels < 32; i++) {
            u8* veh = NULL;
            if (i >= 0 && i < D_00487A94->m_nSize && ((D_00487A94->m_byteMap[i] & 0x80) == 0)) {
                veh = (u8*)D_00487A94->m_pSlots + i * 0xD20;
            }
            if (veh != NULL && FUN_001ffa80(veh) != 0) {
                s16 model = *(s16*)(veh + 0x56);
                CStreamingInfo* info = FUN_003c66b0(self, model);
                if ((info->m_flags & 0x83) == 0) {
                    s32 k;
                    for (k = 0; k < numModels; k++) {
                        if (models[k] == model) break;
                    }
                    if (k == numModels) {
                        models[numModels] = model;
                        scores[numModels] = 0;
                        numModels++;
                    }
                    if (FUN_003c4318(veh) == 0) {
                        scores[k] += 1;
                    } else {
                        scores[k] += 5;
                    }
                }
            }
        }
        while (FUN_002bbb00(D_0051F420) < size) {
            s32 bestIdx = -1;
            s32 bestScore = 10000;
            for (i = 0; i < numModels; i++) {
                if (models[i] != -1 && scores[i] < bestScore) {
                    bestScore = scores[i];
                    bestIdx = i;
                }
            }
            if (bestIdx == -1) break;
            s32 delModel = models[bestIdx];
            FUN_003c6780(self, delModel);
            FUN_003c6890(self, delModel);
            for (i = 0; i < D_00487A94->m_nSize; i++) {
                u8* veh = NULL;
                if (i >= 0 && i < D_00487A94->m_nSize && ((D_00487A94->m_byteMap[i] & 0x80) == 0)) {
                    veh = (u8*)D_00487A94->m_pSlots + i * 0xD20;
                }
                if (veh != NULL && FUN_001ffa80(veh) != 0 && *(s16*)(veh + 0x56) == delModel) {
                    FUN_002b33a0(veh);
                }
            }
            models[bestIdx] = -1;
            if (FUN_003c9c90(self) != 0 || FUN_003c9f10(self, 0x83) != 0) {
                FUN_002e5790(size, 1);
            }
        }
    }

    s32 done = 0;
    while (FUN_002bbb00(D_0051F420) < size && !done) {
        for (i = 0; i < 20; i++) {
            models[i] = 0;
        }
        while (true) {
            s32 bestIdx = -1;
            s32 bestScore = 10000;
            for (i = 0; i < 20; i++) {
                s32 m = self->m_vehiclesLoaded[i];
                if (m != -1 && models[i] == 0 && FUN_003c6738(self, m) != 0) {
                    CStreamingInfo* info = FUN_003c66b0(self, m);
                    if ((info->m_flags & 0x83) == 0) {
                        u8* mi = GetModelInfo(m);
                        s32 score = *(s16*)(mi + 0x1C);
                        for (j = 0; j < D_00487A98->m_nSize; j++) {
                            u8* ped = NULL;
                            if (j >= 0 && j < D_00487A98->m_nSize && ((D_00487A98->m_byteMap[j] & 0x80) == 0)) {
                                ped = (u8*)D_00487A98->m_pSlots + j * 0x8C0;
                            }
                            if (ped != NULL && *(s16*)(ped + 0x56) == m) {
                                if (FUN_003c4318(ped) != 0) {
                                    score += 5;
                                }
                            }
                        }
                        if (score < bestScore) {
                            bestScore = score;
                            bestIdx = i;
                        }
                    }
                }
            }
            if (bestIdx == -1) {
                done = 1;
                break;
            }
            s32 targetModel = self->m_vehiclesLoaded[bestIdx];
            for (j = 0; j < D_00487A98->m_nSize; j++) {
                u8* ped = NULL;
                if (j >= 0 && j < D_00487A98->m_nSize && ((D_00487A98->m_byteMap[j] & 0x80) == 0)) {
                    ped = (u8*)D_00487A98->m_pSlots + j * 0x8C0;
                }
                if (ped != NULL && *(s16*)(ped + 0x56) == targetModel) {
                    if (FUN_003e69f0(ped) != 0) {
                        FUN_0018fa50(ped, 1);
                        typedef void (*VtblFn)(void*, s32);
                        (*(VtblFn*)(*(u8**)(ped + 0x5C) + 0x10))(ped, 3);
                    }
                }
            }
            if (FUN_003c8f60(self) != 0 || FUN_003c9f10(self, 0x83) != 0) {
                break;
            }
            models[bestIdx] = 1;
        }
        if (!done) {
            FUN_002e5790(size, 1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003ca188);
#endif

INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CAEC0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003caec8(CStreaming* self, void** list, u32 size) {
    u8** node = (u8**)*list;
    while (node != NULL) {
        u8* entity = node[0];
        node = (u8**)node[2];
        if ((*(u64*)(entity + 0x48) & 0x480000000ULL) == 0 && *(s32*)(entity + 0x50) != 0) {
            s16 model = *(s16*)(entity + 0x56);
            CStreamingInfo* info = FUN_003c66b0(self, model);
            if (info->m_unk00 + 4 != 0) { /* info->m_next != NULL? offset 4 is m_next */
                /* Wait: *(int*)(info + 4) != 0 is info->m_next != NULL */
            }
            if (info->m_next != NULL && *(u8**)(FUN_0024a430() + 0x530) != entity) {
                typedef void (*VtblFn)(void*);
                (*(VtblFn*)(*(u8**)(entity + 0x5C) + 0x28))(entity);
                u8* mi = GetModelInfo(model);
                if (*(s16*)(mi + 0x1C) == 0) {
                    FUN_003c8618(self, model);
                    FUN_002e5790(size, 0);
                    if (size <= FUN_002bbb00(D_0051F420)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003caec8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003cb010(CStreaming* self, void** list, u32 size) {
    u8** node = (u8**)*list;
    while (node != NULL) {
        u8* entity = node[0];
        node = (u8**)node[2];
        if ((*(u64*)(entity + 0x48) & 0x480000000ULL) == 0 && *(s32*)(entity + 0x50) != 0) {
            if (FUN_003c42c0(entity) == 0 || (*(u64*)(entity + 0x48) & 0x40000000000ULL) != 0) {
                s16 model = *(s16*)(entity + 0x56);
                CStreamingInfo* info = FUN_003c66b0(self, model);
                if (info->m_next != NULL) {
                    typedef void (*VtblFn)(void*);
                    (*(VtblFn*)(*(u8**)(entity + 0x5C) + 0x28))(entity);
                    u8* mi = GetModelInfo(model);
                    if (*(s16*)(mi + 0x1C) == 0) {
                        FUN_003c8618(self, model);
                        FUN_002e5790(size, 0);
                        if (size <= FUN_002bbb00(D_0051F420)) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003cb010);
#endif

void FUN_003cb168(CStreaming* self, void** list) {
    u8** node = (u8**)*list;
    while (node != NULL) {
        u8* entity = node[0];
        node = (u8**)node[2];
        if ((*(u64*)(entity + 0x48) & 0x480000000ULL) == 0) {
            typedef void (*VtblFn)(void*);
            (*(VtblFn*)(*(u8**)(entity + 0x5C) + 0x28))(entity);
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003cb1d0(CStreaming* self) {
    s32 x, y;
    for (x = 0; x < 50; x++) {
        for (y = 0; y < 50; y++) {
            u8** sec = FUN_00472698(x, y);
            FUN_003cb168(self, (void**)sec);
            FUN_003cb168(self, (void**)((u8*)sec + 0x04));
            FUN_003cb168(self, (void**)((u8*)sec + 0x0C));
            FUN_003cb168(self, (void**)((u8*)sec + 0x10));
            FUN_003cb168(self, (void**)((u8*)sec + 0x30));
            FUN_003cb168(self, (void**)((u8*)sec + 0x34));
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003cb1d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003cb2c8(CStreaming* self, f32* pos) {
    s32 sx = (s32)(pos[0] * 0.0125f + 30.0f);
    s32 sy = (s32)(pos[1] * 0.0125f + 25.0f);
    if (sx > 49) sx = 49;
    if (sy > 49) sy = 49;
    if (sx < 0) sx = 0;
    if (sy < 0) sy = 0;

    s32 x, y;
    for (x = 0; x < 50; x++) {
        for (y = 0; y < 50; y++) {
            if (absf((f32)(sx - x)) > 3.0f && absf((f32)(sy - y)) > 3.0f) {
                u8** sec = FUN_00472698(x, y);
                FUN_003cb168(self, (void**)sec);
                FUN_003cb168(self, (void**)((u8*)sec + 0x04));
                FUN_003cb168(self, (void**)((u8*)sec + 0x0C));
                FUN_003cb168(self, (void**)((u8*)sec + 0x10));
                FUN_003cb168(self, (void**)((u8*)sec + 0x30));
                FUN_003cb168(self, (void**)((u8*)sec + 0x34));
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003cb2c8);
#endif

INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CB4C8);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003cb4d0(CStreaming* self) {
    s32 i;
    for (i = 0; i < 20; i++) {
        FUN_003cbd20();
    }
    CStreamingInfo* sentinel = (CStreamingInfo*)((u8*)self + 0xCC);
    CStreamingInfo* info = sentinel->m_next;
    while (info != sentinel) {
        s32 model = (s32)(info - self->m_aInfoForModel);
        info = info->m_next;
        if (model < self->m_txdOffset) {
            u8* mi = GetModelInfo(model);
            if (*(s16*)(mi + 0x1C) == 0) {
                FUN_003c8618(self, model);
                info = sentinel->m_next;
            }
        } else if (model < self->m_colOffset) {
            s32 txd = FUN_003c6710(self, model);
            if (FUN_003a5e00(txd) == 0 && FUN_003c8b48(self, txd) == 0) {
                FUN_003c8618(self, model);
            }
        } else if (model < self->m_animOffset) {
            FUN_003c6700(self, model);
            FUN_003c8618(self, model);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003cb4d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003cb640(CStreaming* self, u32 size) {
    CStreamingInfo* sentinel = (CStreamingInfo*)((u8*)self + 0xCC);
    CStreamingInfo* info = sentinel->m_next;
    while (info != sentinel) {
        s32 model = (s32)(info - self->m_aInfoForModel);
        info = info->m_next;
        if (model >= self->m_txdOffset && model < self->m_colOffset) {
            s32 txd = FUN_003c6710(self, model);
            if (FUN_003a5e00(txd) == 0 && FUN_003c8b48(self, txd) == 0) {
                FUN_003c8618(self, model);
                FUN_002e5790(size, 0);
                if (size <= FUN_002bbb00(D_0051F420)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/streaming3", FUN_003cb640);
#endif

void FUN_003cb760(CStreaming* self, u32 size) {
    FUN_003cd710();
    while (true) {
        if (size <= FUN_002bbb00(D_0051F420)) {
            return;
        }
        if (FUN_003c9f10(self, 0x83) == 0) {
            break;
        }
        FUN_002e5790(size, 0);
    }
    FUN_003ca188(self, size);
}

void FUN_003cb7d8(CStreaming* self) {
    (void)self;
}

void FUN_003cb7e0(CStreaming* instance) {
    D_00489FF8 = instance;
    FUN_003c6598(instance);
}

void FUN_003cb800(void) {
    FUN_003c65f0(D_00489FF8);
}

void FUN_003cb828(void) {
    FUN_003cb900(0xE, 1, D_004BDB20);
    FUN_003cb900(0x8, 1, D_004BDB20);
    FUN_003cb900(0x23, 1, D_004BDB20);
}

void FUN_003cb880(void) {
    FUN_003c8ca8(D_00489FF8);
}

void FUN_003cb8a8(void) {
    FUN_003cb900(0x14E, 1, D_004BDB30);
    FUN_003cb900(0x16C, 1, D_004BDB30);
    FUN_003cb900(0x159, 1, D_004BDB30);
}

void FUN_003cb900(s32 model, u32 flags, const char* name) {
    FUN_003c7ed8(D_00489FF8, model, flags, name);
}

void FUN_003cb938(s32 model, const char* name) {
    FUN_003c7ed8(D_00489FF8, model, 0, name);
}

void FUN_003cb968(s32 model, const char* name, u32 flags) {
    FUN_003c81b0(D_00489FF8, model, name, flags);
}

void FUN_003cb9a0(s32 model, const char* name, u32 flags) {
    FUN_003c81b0(D_00489FF8, model + 0xF, name, flags);
}

void FUN_003cb9d8(void) {
    FUN_003c6c78(D_00489FF8);
}

void FUN_003cba00(s32 model) {
    FUN_003c8618(D_00489FF8, model);
}

void FUN_003cba28(void) {
    FUN_003c7048(D_00489FF8, 0, 0);
}

void FUN_003cba50(s32 bPriority) {
    FUN_003c7048(D_00489FF8, 1, bPriority);
}

s32 FUN_003cba78(s32 model) {
    return FUN_003c6738(D_00489FF8, model);
}

s32 FUN_003cbaa0(s32 idx) {
    return FUN_003c6738(D_00489FF8, FUN_003cbb70(idx));
}

s32 FUN_003cbad0(s32 model) {
    return FUN_003c6738(D_00489FF8, model + 0xF);
}

u8 FUN_003cbaf8(s32 idx) {
    return FUN_003cbdc8(FUN_003cbb20(idx));
}

s32 FUN_003cbb20(s32 idx) {
    return FUN_003c66d0(D_00489FF8, idx);
}

s32 FUN_003cbb48(s32 idx) {
    return FUN_003c66e0(D_00489FF8, idx);
}

s32 FUN_003cbb70(s32 idx) {
    return FUN_003c66f0(D_00489FF8, idx);
}

void FUN_003cbb98(s32 idx, u32 flags) {
    FUN_003c7ed8(D_00489FF8, FUN_003c66f0(D_00489FF8, idx), flags, NULL);
}

void FUN_003cbbe8(s32 idx, u32 flags) {
    FUN_003c7ed8(D_00489FF8, FUN_003c66d0(D_00489FF8, idx), flags, NULL);
}

void FUN_003cbc38(s32 idx, u32 flags) {
    FUN_003c7ed8(D_00489FF8, FUN_003c66e0(D_00489FF8, idx), flags, NULL);
}

void FUN_003cbc88(s32 idx) {
    FUN_003c8618(D_00489FF8, FUN_003c66f0(D_00489FF8, idx));
}

void FUN_003cbcc0(s32 idx) {
    FUN_003c8618(D_00489FF8, FUN_003c66e0(D_00489FF8, idx));
}

void FUN_003cbcf8(void) {
    FUN_0047ebf8((u8*)D_00489FF8 + 0xD8);
}

void FUN_003cbd20(void) {
    FUN_003c8f60(D_00489FF8);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CBD48);

void FUN_003cbd50(void) {
    FUN_003cb4d0(D_00489FF8);
}

void FUN_003cbd78(void) {
    FUN_003c6760(D_00489FF8);
}

void FUN_003cbda0(void) {
    FUN_003c6768(D_00489FF8);
}

u8 FUN_003cbdc8(s32 model) {
    return FUN_003c66b0(D_00489FF8, model)->m_flags;
}

s32 FUN_003cbdf8(void) {
    return D_00489FF8->m_numStreamInfo;
}

INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CBE08);

void FUN_003cbe10(void) {
    FUN_003c7c58(D_00489FF8);
}

void FUN_003cbe38(void) {
    FUN_003cb7d8(D_00489FF8);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CBE60);

void FUN_003cbe68(void* pos) {
    FUN_003c89c0(D_00489FF8, pos);
}

void FUN_003cbe90(void* pos) {
    FUN_003c8a00(D_00489FF8, pos);
}

void FUN_003cbeb8(s32 model) {
    FUN_003c6780(D_00489FF8, model);
}

void FUN_003cbee0(s32 model) {
    FUN_003c6890(D_00489FF8, model);
}

void FUN_003cbf08(s32 model) {
    FUN_003c68f0(D_00489FF8, model);
}

void FUN_003cbf30(s32 idx) {
    FUN_003c68f0(D_00489FF8, FUN_003cbb70(idx));
}

void FUN_003cbf60(s32 model) {
    FUN_003c68f0(D_00489FF8, model + 0xF);
}

void FUN_003cbf88(s32 model) {
    FUN_003c6ae0(D_00489FF8, model);
}

void FUN_003cbfb0(s32 idx) {
    FUN_003c68f0(D_00489FF8, FUN_003cbb70(idx));
}

void FUN_003cbfe0(s32 model) {
    FUN_003c6ae0(D_00489FF8, model + 0xF);
}

void FUN_003cc008(void) {
    FUN_003c6778(D_00489FF8);
}

void FUN_003cc030(u32 size) {
    FUN_003cb760(D_00489FF8, size);
}

void FUN_003cc058(f32* pos) {
    FUN_003cb2c8(D_00489FF8, pos);
}

void FUN_003cc080(void) {
    FUN_003c9b08(D_00489FF8);
}

void FUN_003cc0a8(void* pos) {
    FUN_003c95d0(D_00489FF8, pos);
}

void FUN_003cc0d0(void) {
}

void FUN_003cc0d8(void) {
}

void FUN_003cc0e0(void) {
}

s32 FUN_003cc0e8(s32 idx) {
    return FUN_003c9080(D_00489FF8, idx);
}

INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CC110);

void FUN_003cc118(void) {
    FUN_003cb1d0(D_00489FF8);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CC140);

void FUN_003cc148(s32 val) {
    *(s32*)((u8*)D_00489FF8 + 0xF0) = val;
}

void FUN_003cc158(s32 model, u16 nextID) {
    FUN_003c66b0(D_00489FF8, model)->m_nextID = nextID;
}

INCLUDE_ASM("asm/nonmatchings/streaming3", func_003CC190);

}
