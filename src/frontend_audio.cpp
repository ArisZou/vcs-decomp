#include "common.h"

extern "C" {
    extern u8 SampleManager[] __asm__("D_004CDA08");
    extern u8 MusicManager[] __asm__("D_004E41E0");
    extern f32 D_004E4800[];
    extern u8 AudioManager[] __asm__("D_00514A90");
    extern void* gpMenuPrefs __asm__("D_0048F3D0");
    extern u8 D_004CD2A8;
    extern u32 gpFrontendSource __asm__("D_0048FCB0");
    extern u32 m_snTimeInMillisecondsPauseMode __asm__("D_00488280");
    extern u8 D_00486140;
    extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");

    void FUN_00188890(u32, u32);
    void* FUN_00188940(u8*);
    void FUN_00189198(u8*);
    u32 FUN_0018b738(void);
    u32 FUN_0018ba10(u8*, u8*);
    u32 FUN_0018bab8(u8*, u8*);
    u32 FUN_0018cb18(void);
    void FUN_0018cb40(u32);
    void FUN_0018cb60(u32);
    void FUN_0018cc28(void);
    void FUN_0018cc58(u32, u32);

    void PlayMissionAudioTrack(void*, u8) __asm__("FUN_0010e618");
    void StartMissionAudioStreamAtOffset(void*, u8) __asm__("FUN_0010e678");
    void StopMissionAudioStreamIfPlaying(void*) __asm__("FUN_0010e6b8");
    void StopMissionAudioTrack(void*) __asm__("FUN_0010e648");
    u32 GetMissionAudioStreamPositionMs(void*) __asm__("FUN_0010e6f0");
    void SetMissionAudioStreamVolume(void*, u8, u8, u8, u8, u8) __asm__("FUN_0010e780");
    u32 QuerySfxRpcStatus(void*) __asm__("FUN_0010e8d0");
    void* FUN_001b5768(void*);
    u8 FUN_002af270(void*);
    void DelayThread(s32) __asm__("FUN_00468318");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    void FrontendSource_Alloc(void) __asm__("FUN_00473e30");
}

extern "C" {

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_001879d0);

#ifdef NON_MATCHING
void FUN_00188890(u32 param_1, u32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        s32 i;
        for (i = 2; i >= 0; i--) {
            s32 j;
            for (j = 14; j >= 0; j--) {
            }
            for (j = 14; j >= 0; j--) {
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188890);
#endif

void FUN_00188910(void) {
    FUN_00188890(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", func_00188930);

#ifdef NON_MATCHING
void* FUN_00188940(u8* param_1) {
    s32 i;
    param_1[0x576] = 0x71;
    param_1[0x578] = 4;
    param_1[1] = 1;
    *(u32*)(param_1 + 0x5f8) = 0;
    *(u32*)(param_1 + 0x5fc) = 0;
    *(u32*)(param_1 + 0x604) = 0;
    param_1[0] = 0;
    param_1[0x10] = 0;
    param_1[2] = 0;
    param_1[0x575] = 0x71;
    param_1[0x577] = 4;
    *(u32*)(param_1 + 0x608) = 0;
    param_1[0x60c] = 0;
    param_1[3] = 0;
    for (i = 8; i >= 0; i--) {
        ((u32*)(param_1 + 0x588))[i] = 0;
    }
    param_1[0xa] = 0x71;
    *(s32*)(param_1 + 0x610) = -1;
    *(u32*)(param_1 + 0x5ac) = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    *(s32*)(param_1 + 0x14) = -1;
    param_1[4] = 0;
    *(u32*)(param_1 + 0x5b0) = 0;
    *(u32*)(param_1 + 0x5d4) = 0;
    *(u32*)(param_1 + 0x5d0) = 0;
    *(u32*)(param_1 + 0x5e0) = 0;
    *(u32*)(param_1 + 0x618) = 0;
    param_1[8] = 0x71;
    param_1[9] = 0;
    param_1[0xb] = 0;
    *(u32*)(param_1 + 0xc) = 0;
    *(u32*)(param_1 + 0x5e4) = 0;
    *(u32*)(param_1 + 0x5e8) = 0;
    *(u32*)(param_1 + 0x5f0) = 0;
    param_1[0x5f4] = 0;
    param_1[0x614] = 0;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188940);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188a20);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188cc0);

void FUN_00188ed0(u8* param_1) {
    u32 lVar1;
    if (*param_1 != 0) {
        lVar1 = FUN_0018cb18();
        if (lVar1 == 0) {
            *param_1 = 0;
        } else {
            FUN_0018cb40(0);
            *param_1 = 0;
        }
    }
}

#ifdef NON_MATCHING
void FUN_00188f18(u8* param_1, u8 param_2, s32 param_3) {
    if (*param_1 != 0 && param_2 < 0x71) {
        param_1[0x56d] = param_2;
        param_1[0x56c] = 1;
        if (param_3 != -1) {
            u32 len = *(u32*)(param_2 * 0xc + param_1 + 0x18);
            *(u32*)(param_1 + 0x570) = (u32)param_3 % len;
            *(s32*)(param_2 * 0xc + param_1 + 0x1c) = param_3;
        } else {
            *(s32*)(param_1 + 0x570) = -1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188f18);
#endif

void FUN_00188f80(u8* param_1, s32 param_2, u32 param_3) {
    *(u32*)(param_2 * 0xc + param_1 + 0x1c) = param_3;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
u8 FUN_00188f98(u8* param_1) {
    if (*param_1 != 0) {
        if (FUN_0018b738() != 0) {
            u8* veh = (u8*)FUN_001b5768(AudioManager);
            if (veh != NULL) {
                if (FUN_0018ba10(param_1, veh) == 0 && FUN_0018bab8(param_1, veh) == 0) {
                    if (gpFrontendSource == 0) {
                        FrontendSource_Alloc();
                    }
                    return veh[0x2ba];
                }
                u8 r = param_1[0x574];
                return (r == 0x71) ? 0x1f : r;
            }
        }
        u8 r = param_1[0x574];
        return (r == 0x71) ? 9 : r;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188f98);
#endif

u32 FUN_00189078(u8* param_1, u8 param_2) {
    if (FUN_0018cb18()) {
        if (param_1[0x576] == param_2) {
            return 1;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
void FUN_001890c0(u8* param_1, u8 param_2) {
    if (*param_1 != 0) {
        if (FUN_0018b738() == 0) {
            param_1[0x574] = param_2;
        } else {
            u8* veh = (u8*)FUN_001b5768(AudioManager);
            if (veh != NULL) {
                if (FUN_0018ba10(param_1, veh) != 0 || FUN_0018bab8(param_1, veh) != 0) {
                    param_1[0x574] = param_2;
                } else {
                    veh[0x2ba] = param_2;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_001890c0);
#endif

void FUN_00189150(u8* param_1) {
    if (FUN_00189078(param_1, 0x17) != 0) {
        param_1[0x60c] = 1;
        *(u32*)(param_1 + 0x608) = GetMissionAudioStreamPositionMs(SampleManager);
    }
}
__asm__(".balign 8\n");

void FUN_00189198(u8* param_1) {
    param_1[0x60c] = 0;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_001891a0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", func_00189308);

void FUN_00189310(u8* param_1, s32 param_2) {
    *(s32*)(param_1 + 0x568) = param_2;
    param_1[0x564] = 1;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", func_00189320);

#ifdef NON_MATCHING
void FUN_00189328(u8* param_1) {
    if (param_1[0x575] == 0x6f) {
        u8* veh = (u8*)FUN_001b5768(AudioManager);
        u8 val = 10;
        if (veh != NULL) {
            val = veh[0x2ba];
        }
        param_1[0x575] = val;
        u8 cur = param_1[0x575];
        if (cur == 0x6f) {
            if (gpMenuPrefs == NULL) {
                MenuPrefs_Initialise();
            }
            u8 ret = FUN_002af270(gpMenuPrefs);
            param_1[0x575] = ret;
            if (veh != NULL) {
                veh[0x2ba] = ret;
            }
            if (param_1[0x575] == cur) {
                param_1[0x575] = 0;
                if (veh != NULL) {
                    veh[0x2ba] = 0;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00189328);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_001893e8);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_001896a0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00189ad0);

void FUN_0018a240(u8* param_1) {
    *(u32*)(param_1 + 0x618) = 0;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018a248);

#ifdef NON_MATCHING
f32 FUN_0018a4b8(void) {
    f32 z = TheCamera_m_matrix_pos_z;
    if (z <= 20.0f) {
        return 1.0f;
    }
    if (z >= 90.0f) {
        return 0.0f;
    }
    return 1.0f - (z - 20.0f) * (1.0f / 70.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018a4b8);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018a538);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018a8c0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018aad8);

u32 FUN_0018b350(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b358);

#ifdef NON_MATCHING
void FUN_0018b450(u8* param_1) {
    if (param_1[0] != 0 && param_1[2] == 0 && param_1[0x578] == 2) {
        if (param_1[9] != 0) {
            D_00486140 = 0;
            param_1[0x576] = 0x71;
            param_1[8] = 0x71;
            param_1[9] = 0;
            param_1[0x57b] = 0x71;
            param_1[0x575] = 0x71;
        }
        FUN_0018cc28();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b450);
#endif

void FUN_0018b4b8(u8* param_1) {
    if (param_1[0] != 0 && param_1[2] == 0 && param_1[0x578] == 2) {
        while (FUN_0018cb18() != 0) {
            FUN_0018cb40(0);
            DelayThread(1000);
        }
        param_1[0x576] = 0x71;
    }
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b530);

void FUN_0018b610(u8* param_1) {
    if ((param_1[0x577] == 0) || (param_1[0x578] == 0)) {
        param_1[0x575] = 0x71;
    }
}

void FUN_0018b638(u8* param_1, u8 param_2) {
    if (((param_1[0] != 0) && (param_1[2] == 0)) && (param_1[9] == 0)) {
        param_1[8] = param_2;
    }
}

void FUN_0018b668(u8* param_1) {
    u32 uVar2;
    s32* piVar1;
    u8* base;
    uVar2 = 0;
    base = param_1 + 0x20;
    do {
        piVar1 = (s32*)(uVar2 * 0xc + base);
        uVar2 = uVar2 + 1 & 0xff;
        *piVar1 = *piVar1 + 1;
    } while (uVar2 < 0x35);
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
u32 FUN_0018b6a8(u8* param_1, u32 param_2) {
    u32 idx = param_2 & 0xff;
    u32 pos = *(u32*)(idx * 0xc + param_1 + 0x1c);
    u32 ret = pos + *(s32*)(idx * 0xc + param_1 + 0x20) * 0x5dc + 100;
    if (idx - 0x15 < 8) {
        ret = pos;
    } else if (idx > 8) {
        ret = 0;
    }
    u32 len = *(u32*)(idx * 0xc + param_1 + 0x18);
    if (len < ret && idx != 0x17) {
        ret %= len;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b6a8);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b738);

#ifdef NON_MATCHING
u8 FUN_0018b820(u8* param_1) {
    u8* veh = (u8*)FUN_001b5768(AudioManager);
    if (veh == NULL) {
        return 9;
    }
    if (FUN_0018ba10(param_1, veh) != 0) {
        return 9;
    }
    if (FUN_0018bab8(param_1, veh) != 0) {
        return 0x20;
    }
    if (gpFrontendSource == 0) {
        FrontendSource_Alloc();
    }
    if (veh[0x2ba] == 0x6f) {
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        return FUN_002af270(gpMenuPrefs);
    }
    return veh[0x2ba];
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b820);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b8d8);

#ifdef NON_MATCHING
u32 FUN_0018ba10(u8* param_1, u8* param_2) {
    s16 id = *(s16*)(param_2 + 0x56);
    if (id != 0xdb) {
        if (id < 0xdc) {
            if (id < 0xc3) {
                if (id < 0xc1 && id != -0x3e0 && id != 0xbf) {
                    return 0;
                }
            } else if (id != 0xcf) {
                return 0;
            }
        } else if (id != 0x105) {
            if (id < 0x106) {
                if (id != 0xe3 && id != 0xea) {
                    return 0;
                }
            } else if (id != 0x113 && id != 0x117) {
                return 0;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018ba10);
#endif

u32 FUN_0018bab8(u8* param_1, u8* param_2) {
    u32 v;
    v = *(s16*)(param_2 + 0x56);
    if (v == 0xFFFFFC57u) {
        return D_004CD2A8 != 0;
    }
    return 0;
}

void FUN_0018bae0(u8* param_1, u32 param_2) {
    if (param_2 < 9) {
        *(f32*)(param_1 + 0x5ac) = (f32)m_snTimeInMillisecondsPauseMode;
    }
}

void FUN_0018bb30(void) {
}

u8* FUN_0018bb38(u8* param_1) {
    return param_1 + 0x588;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", func_0018BB40);

u32 FUN_0018bb50(u8* param_1) {
    f32 best = *(f32*)(param_1 + 0x588);
    u32 bestIdx = 0;
    f32* p = (f32*)(param_1 + 0x58c);
    u32 i = 1;
    do {
        f32 val = *p;
        if (best < val) {
            best = val;
            bestIdx = i;
        }
        i++;
        p++;
    } while (i < 9);
    return bestIdx;
}
__asm__(".balign 8\n");

u32 FUN_0018bb98(u8* param_1, s32 param_2, s32 param_3) {
    if (gpFrontendSource == 0) {
        FrontendSource_Alloc();
    }
    return param_2 == param_3;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018bbe0);

void FUN_0018c3d0(u8* param_1) {
    FUN_00189198(param_1);
    u32* vec = (u32*)(param_1 + 0x5f8);
    u32 a = vec[0];
    u32 b = vec[1];
    u32 p;
    for (p = a; p != b; p += 0x20) {
    }
    vec[1] = a;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018c430);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018c5b8);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018c760);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018ca28);

u32 FUN_0018cb18(void) {
    return QuerySfxRpcStatus(SampleManager) != 0;
}

void FUN_0018cb40(u32 param_1) {
    StopMissionAudioStreamIfPlaying(SampleManager);
}

void FUN_0018cb60(u32 param_1) {
    StopMissionAudioStreamIfPlaying(SampleManager);
}

void FUN_0018cb80(u8 param_1, u8 param_2, u8 param_3, u8 param_4, u8 param_5) {
    if (MusicManager[0x576] == 0x6e || MusicManager[0x575] == 0x6e) {
        param_4 = 1;
    }
    SetMissionAudioStreamVolume(SampleManager, param_1, param_2, param_3, param_4, param_5);
}

void FUN_0018cbe8(u32 param_1, u32 param_2, u32 param_3, s32 param_4) {
    if (param_4 != 0) {
        PlayMissionAudioTrack(SampleManager, (u8)param_2);
    } else {
        StartMissionAudioStreamAtOffset(SampleManager, (u8)param_2);
    }
}

void FUN_0018cc28(void) {
    StopMissionAudioTrack(SampleManager);
}

void FUN_0018cc48(void) {
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", func_0018CC50);

void FUN_0018cc58(u32 param_1, u32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        FUN_00188940(MusicManager);
        D_004E4800[0] = 300.7f;
        D_004E4800[1] = -322.0f;
        D_004E4800[2] = 12.0f;
    }
}

void FUN_0018ccb8(void) {
    FUN_0018cc58(1, 0xffff);
}
}
