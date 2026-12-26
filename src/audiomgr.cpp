#include "common.h"
#include "RwTexture.h"

extern "C" {
    extern u32 D_00488388;
    extern u32 D_0048838C;
    extern u32 D_00488380;
    extern u32 D_00488384;
    extern s32 D_00488398;
    extern s32 D_0048839C;
    extern s32 D_004883A0;
    extern s32 gRenderGroupActive __asm__("D_00488370");
    extern u32 D_004883A8;
    extern f32 D_004883B8;
    extern u32 ms_modelInfoPtrs __asm__("D_00486518");
    extern u32 CPedType_ms_apPedType __asm__("D_0048A038");
    extern s32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern s32 m_FrameCounter __asm__("D_004CD124");
    extern u8 bIsRecording __asm__("D_004CD138");
    extern s16 D_004CD444;
    extern u8 D_00488390[];
    extern u8 D_00520DD8[];
    extern f32* D_00520FA8;
    extern u32 D_006EDCBC[];
    extern f32 gWorldOriginOffset __asm__("D_006FE980");
    extern f32 D_006FE984;
    extern f32 D_006FE988;

    void func_002F4F10(void);
    void Timer2_Initialise(void) __asm__("FUN_002f4fa0");
    void* GetRenderManager(void) __asm__("FUN_00265880");
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    u32 FUN_0017a080(void*);
    void FUN_0017a2e0(u32, void*, void*, s32, void*, s32, s32);
    void FUN_0017a488(u32, s32);
    u32 Starter_Init(void*, u32) __asm__("FUN_00102d38");
    void Starter_Clear(u32) __asm__("FUN_00102d70");
    void Starter_AddProgram(u32, void*) __asm__("FUN_00102d80");
    void Starter_BuildPacket(u32) __asm__("FUN_00102de0");
    extern u8 D_002AC800[];
    extern u8 D_002AD6E0[];
    void FUN_002f7b30(void);
    void IdentityPtr(void*) __asm__("FUN_003f9e48");
    void FUN_003f9e50(void*);
    void Timer2_SetInstanceMatrix(void*) __asm__("FUN_002f5560");
    void Timer2_SetShaderProgram(u32) __asm__("FUN_002f5cd8");
    void Timer2_SetStateMode(s32) __asm__("FUN_002f5e30");
    void Timer2_SetRenderMode(s32) __asm__("FUN_002f5d40");
    void Timer2_SetBlendFlag(s32) __asm__("FUN_002f5d68");
    void Timer2_UpdateIm3dClipMatrix(void) __asm__("FUN_002f9388");
    void Timer2_ClipAndDrawLine(s32, s32, void*, void*) __asm__("FUN_002f95e0");
    void Timer2_NoOp(void) __asm__("FUN_002f97e8");
    s64 GetVehicleAppearance(void*) __asm__("FUN_003e6938");
    void* CVehicle_GetPassenger(void*, s32) __asm__("FUN_003f3968");
    f32 CGeneral_GetAngleBetweenPoints(f32, f32, f32, f32) __asm__("FUN_003690b0");
    s64 CWeapon_IsFirearm(void*) __asm__("FUN_002ceb08");
    void CPed_SetCurrentWeapon(void*, s32) __asm__("FUN_00200238");
    void CPed_SetWeaponSlot(void*, s32) __asm__("FUN_00200168");
    void* CPed_GetVehicleAnim(void*) __asm__("FUN_00219438");
    void CPed_SetVehicleAnim(void*, void*) __asm__("FUN_00219418");
    void FUN_003e1048(void*, void*, void*, s32);
    void* GetPad(s32) __asm__("FUN_002852a8");
    void* IsPedPlayer(void*) __asm__("FUN_0020c310");
    s64 CVehicle_IsUpsideDown(void*) __asm__("FUN_003e9878");
    void* FindPlayerPed(void) __asm__("FUN_0024a430");
    void* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    void CPed_SetWantedLevelNoDrop(void*, s32) __asm__("FUN_002379e0");
    void CPed_RestorePreviousObjective(void*) __asm__("FUN_003bc8f8");
    void FUN_00154468(void*, s32);
    void CPed_SetFall(void*, s32, s32, s32) __asm__("FUN_002022f0");
    void FUN_003e11f8(void*, s32);
    void CAnimBlendAssociation_SetFinishCallback(void*, void*, void*) __asm__("FUN_0018ece8");
    void CPed_ClearObjective(void*) __asm__("FUN_003bc778");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    s64 Mul64(u32, s32) __asm__("FUN_00443bc8");
    void CPed_SetWanderPath(void*, s8) __asm__("FUN_00206568");
    void SetPedObjectiveWithTarget(void*, s32, void*) __asm__("FUN_003bb670");
    void CPed_Say(void*, s32) __asm__("FUN_00174a90");
    void SetRadioStation(void*) __asm__("FUN_00212e80");
    void MakeNonDraggedPedsLeaveVehicle(void*, void*, void*, void*, void*) __asm__("FUN_003ef018");
    void* CPed_IsGangMember(void*) __asm__("FUN_0020c320");
    s64 FUN_002864a8(void*);
    s64 CPad_GetLeftStickX(void*) __asm__("FUN_00287640");
    s64 CPad_GetLeftStickY(void*) __asm__("FUN_00287678");
    s64 FUN_00287410(void*);
    s64 FUN_00287430(void*);
    s64 FUN_00287450(void*);
    s64 FUN_00287470(void*);
    void CVehicle_RemovePassenger(void*, void*) __asm__("FUN_003e8ab8");
    void FUN_002fcc80(void*, void*, s32);
    void SetInVehicle(void*, s32) __asm__("FUN_00219cb8");
    void PedSetInCarCB(void*, void*) __asm__("FUN_001fedc8");
    s64 FUN_003efd00(void*);
    s64 CDamageManager_GetDoorStatus(void*, s32) __asm__("FUN_003f4818");
    void CDamageManager_SetDoorStatus(void*, s32, s32) __asm__("FUN_003f47b0");
    void ClearNextPathNode(void*) __asm__("FUN_00218750");
    s64 CWeapon_CanUseSniperZoom(void*) __asm__("FUN_002d07f0");
    void SetStoredState(void*) __asm__("FUN_00392e68");
    void CPed_SetTaskTargetEntity(void*, void*) __asm__("FUN_00218478");
    void SetPedState(void*, s32) __asm__("FUN_00219340");
    void* CPed_GetSeekTarget(void*) __asm__("FUN_00218990");
    void CPed_SetMyVehicle(void*, void*) __asm__("FUN_002195d8");
    void SetDelayedSound(void*, s32, s32) __asm__("FUN_00214a90");
    void CPed_GetPositionToOpenCarDoor(void*, void*, u16, void*) __asm__("FUN_00303800");
    void FUN_003e12a0(f32, void*, s32);
    void SetField78B(void*) __asm__("FUN_00215150");
    void SetFrictionMoveSpeed(void*, void*) __asm__("FUN_003562c0");
    void CPed_SetLastPedState(void*, s32) __asm__("FUN_002190c0");
    void SetMoveState(void*, s32) __asm__("FUN_001ef918");
    void StopDrivingAnims(void*, s32) __asm__("FUN_0030ae08");
    void FUN_002fe7e0(void*, s32);
    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    void DMAudio_PlayOneShot(f32, f32, void*, u32, u16) __asm__("FUN_002fa458");
    void CPed_BlendAnimation(f32, void*, u32, u32, s32) __asm__("FUN_00215868");
    void CPed_AddAnimation(void*, u32, u32, s32) __asm__("FUN_00215928");
    void PedSetDraggedOutCarCB(void*, void*) __asm__("FUN_001fea30");
    s64 IsThisCarBeingCarriedByAnyCrane(void*) __asm__("FUN_00261280");
    void CPed_RestorePreviousState(void*) __asm__("FUN_00392f10");
    s64 IsPedInControl(void*) __asm__("FUN_001fd9e0");
    void CPed_SetDie(f32, void*, void*, s32, s32) __asm__("FUN_0020a3b8");
    s64 CAutomobile_CanPedOpenLocks(void*, void*) __asm__("FUN_003e9930");
    void CPed_RestartNonPartialAnims(void*) __asm__("FUN_001eff60");
    s64 CPed_GetAnimAssociation(void*, u32, s32) __asm__("FUN_002159a8");
    void CPed_ResetPedState(void*) __asm__("FUN_00201ef0");
    void FUN_00305408(void*, void*, void*);
    void FUN_00203e90(f32, void*, void*);
    void FUN_00306fd8(void*, void*, void*);
    s64 IsPointerValid(s32) __asm__("FUN_0020c400");
    s64 IsPedInVehicle(void*) __asm__("FUN_00219d50");
    void CWorld_FindObjectsInRange(f32, void*, s32, void*, s32, void*, s32, s32, s32) __asm__("FUN_00194858");
    s64 IsVehicleNormal(void*) __asm__("FUN_003ea040");
    void trap(s32);

    void FUN_002faea0(s32 a, s32 b) {
    }

    void FUN_002faea8(void) {
        FUN_002faea0(1, 0xffff);
    }

    void FUN_002faec8(void) {
        Timer2_Initialise();
        void FUN_002faef8(void);
        FUN_002faef8();
        GetRenderManager();
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_002faef8(void) {
    u32 uVar1 = FUN_0017a080(AllocMemory(0x140));
    D_00488388 = uVar1;
    FUN_0017a2e0(uVar1, (void*)func_002F4F10, (void*)Timer2_Initialise, 0, D_00488390, 0, 0);
    FUN_0017a488(D_00488388, 1);
    uVar1 = Starter_Init(AllocMemory(0x60), D_00488388);
    D_0048838C = uVar1;
    Starter_Clear(uVar1);
    Starter_AddProgram(D_0048838C, D_002AC800);
    Starter_AddProgram(D_0048838C, (void*)func_002F4F10);
    Starter_AddProgram(D_0048838C, D_002AD6E0);
    Starter_BuildPacket(D_0048838C);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002faef8);
#endif

extern "C" {

    void FUN_002fafc8(void) {
    }
}

#ifdef NON_MATCHING
extern "C" u32 FUN_002fafd0(s16* param_1) {
    if ((f32)param_1[4] < -1726.0f || (f32)param_1[5] < -1822.0f) {
        return 1;
    }
    if ((f32)param_1[4] < 2366.0f && (f32)param_1[5] < 2270.0f) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fafd0);
#endif

extern "C" {
    f32 FUN_002fb080(s16* param_1, s32 param_2) {
        switch (param_2) {
            case 0:
                return (f32)param_1[5] - (-1822.0f);
            case 1:
                return 2270.0f - (f32)param_1[5];
            case 2:
                return (f32)param_1[4] - (-1726.0f);
            case 3:
                return 2366.0f - (f32)param_1[4];
        }
        return 0.0f;
    }

    f32 FUN_002fb138(f32 param_1, f32 param_2, f32 param_3) {
        return param_1 + (param_2 - param_1) * param_3;
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_002fb148(f32 param_1, u16* param_2, u16* param_3, u16* param_4) {
    f32 scale = 3.0517578e-05f;
    f32 half = 0.5f;
    param_4[4] = (s16)(s32)FUN_002fb138((f32)(s16)param_2[4], (f32)(s16)param_3[4], param_1);
    param_4[5] = (s16)(s32)FUN_002fb138((f32)(s16)param_2[5], (f32)(s16)param_3[5], param_1);
    *(s32*)(param_4 + 6) = (s32)FUN_002fb138((f32)*(s32*)(param_2 + 6), (f32)*(s32*)(param_3 + 6), param_1);
    *param_4 = (s16)(s32)(FUN_002fb138((f32)param_2[0] * scale, (f32)param_3[0] * scale, param_1) * 32768.0f + half);
    param_4[1] = (s16)(s32)(FUN_002fb138((f32)param_2[1] * scale, (f32)param_3[1] * scale, param_1) * 32768.0f + half);
    f32 r = FUN_002fb138((f32)((u8*)param_2)[4], (f32)((u8*)param_3)[4], param_1);
    f32 g = FUN_002fb138((f32)((u8*)param_2)[5], (f32)((u8*)param_3)[5], param_1);
    f32 b = FUN_002fb138((f32)((u8*)param_2)[6], (f32)((u8*)param_3)[6], param_1);
    f32 a = FUN_002fb138((f32)((u8*)param_2)[7], (f32)((u8*)param_3)[7], param_1);
    ((u8*)param_4)[4] = (u8)(s32)r;
    ((u8*)param_4)[5] = (u8)(s32)g;
    ((u8*)param_4)[6] = (u8)(s32)b;
    ((u8*)param_4)[7] = (u8)(s32)a;
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fb148);
#endif

#ifdef NON_MATCHING
extern "C" u32 FUN_002fb3c0(u32 param_1, u16* param_2, u32* param_3) {
    u64 buf[64];
    u64* dst = buf;
    u32 i = 0;
    bool clipped = false;
    u16* idx = param_2;
    if (*param_3 != 0) {
        do {
            u32 v = i & 0xffff;
            if (param_2 != NULL) {
                v = *idx;
            }
            u64* src = (u64*)(param_1 + v * 0x10);
            dst[0] = src[0];
            dst[1] = src[1];
            i++;
            if (FUN_002fafd0((s16*)dst) != 0) {
                clipped = true;
            }
            dst += 2;
            idx++;
        } while (i != *param_3);
    }
    if (!clipped) {
        return 0;
    }
    s32 plane = 0;
    u32 outIdx = 1;
    u32 inIdx = 0;
    do {
        u32 curOut = outIdx;
        u64* outBase = buf + outIdx * 0x20;
        u64* outPtr = outBase;
        u32 count = *param_3;
        if (count != 0) {
            u64* inPtr = buf + inIdx * 0x20;
            for (u32 j = 0; j != *param_3; j++, inPtr += 2) {
                u64* nextPtr = (j == *param_3 - 1) ? (buf + inIdx * 0x20) : (inPtr + 2);
                f32 d1 = FUN_002fb080((s16*)inPtr, plane);
                f32 d2 = FUN_002fb080((s16*)nextPtr, plane);
                if (d1 < 0.0f) {
                    if (0.0f <= d2) {
                        FUN_002fb148(d1 / (d1 - d2), (u16*)inPtr, (u16*)nextPtr, (u16*)outPtr);
                        outPtr += 2;
                    }
                } else if (0.0f <= d2) {
                    outPtr[0] = inPtr[0];
                    outPtr[1] = inPtr[1];
                    outPtr += 2;
                } else {
                    outPtr[0] = inPtr[0];
                    outPtr[1] = inPtr[1];
                    FUN_002fb148(d1 / (d1 - d2), (u16*)inPtr, (u16*)nextPtr, (u16*)(outPtr + 2));
                    outPtr += 4;
                }
            }
        }
        u32 newCount = (u32)((u8*)outPtr - (u8*)outBase) >> 4;
        *param_3 = newCount;
        if (newCount < 3) {
            return 1;
        }
        plane++;
        outIdx = curOut ^ 1;
        inIdx = curOut;
    } while (plane != 4);
    u64* finalOut = (u64*)D_00520DD8;
    u64* finalIn = buf + outIdx * 0x20;
    for (u32 j = 0; j != *param_3; j++) {
        finalOut[0] = finalIn[0];
        finalOut[1] = finalIn[1];
        finalOut += 2;
        finalIn += 2;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fb3c0);
#endif

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fb690);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fb9d0);

INCLUDE_ASM("asm/nonmatchings/audiomgr", func_002FBD48);

extern "C" void FUN_002fbd50(u32 a, u32 b, u32 c, u32 d, u32 e) {
    void FUN_002fb9d0(u32, u32, u32, u32, u32, u32, u32);
    FUN_002fb9d0(a, b, c, d, e, 0, 0);
}

extern "C" {

    void FUN_002fbd70(void* a, u32 b) {
    }
}

extern "C" u32 RwIm2DRenderLine(RwIm2DVertexRaw* param_1, u32 param_2, s32 param_3, s32 param_4) __asm__("FUN_002fbd78");
extern "C" u32 RwIm2DRenderLine(RwIm2DVertexRaw* param_1, u32 param_2, s32 param_3, s32 param_4) {
    RwIm2DVertexRaw tmp[2];
    tmp[0] = param_1[param_3];
    tmp[1] = param_1[param_4];
    FUN_002fbd70(tmp, 2);
    FUN_002fbd50(2, 0, 2, 0, (u32)tmp);
    return 1;
}

extern "C" {
    u32 RwIm2DRenderPrimitive(u32 param_1, u32 param_2, u32 param_3) __asm__("FUN_002fbe08");
    u32 RwIm2DRenderPrimitive(u32 param_1, u32 param_2, u32 param_3) {
        FUN_002fbd70((void*)param_2, param_3);
        FUN_002fbd50(param_1, 0, param_3, 0, param_2);
        return 1;
    }

    u32 RwIm2DRenderIndexedPrimitive(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5) __asm__("FUN_002fbe68");
    u32 RwIm2DRenderIndexedPrimitive(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5) {
        FUN_002fbd70((void*)param_2, param_3);
        FUN_002fbd50(param_1, 2, param_5, param_4, param_2);
        return 1;
    }
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
extern "C" void FUN_002fbed8(f32* param_1, f32* param_2) {
    if (param_2 != NULL) {
        param_1[0] = param_2[0];
        param_1[1] = param_2[1];
        param_1[2] = param_2[2];
        param_1[3] = 0.0f;
        param_1[4] = param_2[4];
        param_1[5] = param_2[5];
        param_1[6] = param_2[6];
        param_1[7] = 0.0f;
        param_1[8] = param_2[8];
        param_1[9] = param_2[9];
        param_1[10] = param_2[10];
        param_1[11] = 0.0f;
        param_1[12] = param_2[12];
        param_1[13] = param_2[13];
        param_1[14] = param_2[14];
        param_1[15] = 1.0f;
    } else {
        param_1[0] = 1.0f;
        param_1[1] = 0.0f;
        param_1[2] = 0.0f;
        param_1[3] = 0.0f;
        param_1[4] = 0.0f;
        param_1[5] = 1.0f;
        param_1[6] = 0.0f;
        param_1[7] = 0.0f;
        param_1[8] = 0.0f;
        param_1[9] = 0.0f;
        param_1[10] = 1.0f;
        param_1[11] = 0.0f;
        param_1[12] = 0.0f;
        param_1[13] = 0.0f;
        param_1[14] = 0.0f;
        param_1[15] = 1.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fbed8);
#endif

#ifdef NON_MATCHING
extern "C" u32 RwIm3DTransform(u32 param_1, u32 param_2, f32* param_3) __asm__("FUN_002fbfa8");
extern "C" u32 RwIm3DTransform(u32 param_1, u32 param_2, f32* param_3) {
    f32 mat[16];
    IdentityPtr(mat);
    D_00488380 = param_1;
    D_00488384 = param_2;
    if (param_3 != NULL) {
        mat[0] = param_3[0];
        mat[1] = param_3[1];
        mat[2] = param_3[2];
        mat[4] = param_3[4];
        mat[5] = param_3[5];
        mat[6] = param_3[6];
        mat[8] = param_3[8];
        mat[9] = param_3[9];
        mat[10] = param_3[10];
        mat[12] = param_3[12];
        mat[13] = param_3[13];
        mat[14] = param_3[14];
        mat[15] = 1.0f;
        mat[3] = 0.0f;
        mat[7] = 0.0f;
        mat[11] = 0.0f;
    } else {
        FUN_003f9e50(mat);
    }
    mat[12] += gWorldOriginOffset;
    mat[13] += (&gWorldOriginOffset)[1];
    mat[14] += (&gWorldOriginOffset)[2];
    Timer2_SetInstanceMatrix(mat);
    Timer2_SetShaderProgram(D_0048838C);
    Timer2_SetStateMode(1);
    Timer2_SetRenderMode(0xd);
    Timer2_SetBlendFlag(1);
    FUN_002fbed8((f32*)0x520d98, param_3);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fbfa8);
#endif

extern "C" u32 RwIm3DRenderLine(s32 param_1, s32 param_2) __asm__("FUN_002fc0f8");
extern "C" u32 RwIm3DRenderLine(s32 param_1, s32 param_2) {
    RwIm3DVertex v[2];
    f32* p1 = (f32*)(param_1 * 0x18 + D_00488380);
    f32* p2 = (f32*)(param_2 * 0x18 + D_00488380);
    v[0].x = p1[0];
    v[0].y = p1[1];
    v[0].z = p1[2];
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[0].col = ((u8*)p1)[0x17] * 0x1000000 + ((u8*)p1)[0x16] * 0x10000 + ((u8*)p1)[0x15] * 0x100 + ((u8*)p1)[0x14];
    v[1].x = p2[0];
    v[1].y = p2[1];
    v[1].z = p2[2];
    v[1].u = 1.0f;
    v[1].v = 1.0f;
    v[1].col = ((u8*)p2)[0x17] * 0x1000000 + ((u8*)p2)[0x16] * 0x10000 + ((u8*)p2)[0x15] * 0x100 + ((u8*)p2)[0x14];
    Timer2_UpdateIm3dClipMatrix();
    Timer2_ClipAndDrawLine(0, 8, &v[0], &v[1]);
    Timer2_NoOp();
    return 1;
}

extern "C" {
    u32 RwIm3DEnd(void) __asm__("FUN_002fc1f0");
    u32 RwIm3DEnd(void) {
        Timer2_SetBlendFlag(0);
        return 1;
    }
}

extern "C" void FUN_002fc210(f32* param_1, s32* param_2, s32 param_3) {
    s32 off = param_3 * 0x10;
    *(f32*)(off + param_2[0]) = param_1[0];
    *(f32*)(off + param_2[0] + 4) = param_1[1];
    *(f32*)(off + param_2[0] + 8) = param_1[2];
    *(u32*)(off + param_2[0] + 0xc) = 0;
    *(u32*)(off + param_2[2]) = ((u8*)param_1)[0x14];
    *(u32*)(off + param_2[2] + 4) = ((u8*)param_1)[0x15];
    *(u32*)(off + param_2[2] + 8) = ((u8*)param_1)[0x16];
    *(u32*)(off + param_2[2] + 0xc) = ((u8*)param_1)[0x17];
    *(s32*)(off + param_2[3]) = (s32)(param_1[3] * 255.0f);
    *(s32*)(off + param_2[3] + 4) = (s32)(param_1[4] * 255.0f);
    *(u32*)(off + param_2[3] + 8) = 0xff;
}

extern "C" {
    void FUN_002fc2e0(void) {
    }
}

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fc2e8);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fc838);

extern "C" {
    void FUN_002fcc28(void) {
        D_004CD444 = 0;
    }

    void FUN_002fcc38(void) {
    }

    void FUN_002fcc40(void) {
        bIsRecording = 0;
    }

    void FUN_002fcc50(void) {
    }

    void FUN_002fcc58(void) {
    }

    void FUN_002fcc60(void) {
    }

    u64 FUN_002fcc68(void) {
        return 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/audiomgr", func_002FCC70);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fcc80);

#ifdef NON_MATCHING
extern "C" u32 CPed_IsFacingEntity(f32 param_1, u8* param_2, u8* param_3) __asm__("FUN_002fce00");
extern "C" u32 CPed_IsFacingEntity(f32 param_1, u8* param_2, u8* param_3) {
    f32 angle = CGeneral_GetAngleBetweenPoints(*(f32*)(param_3 + 0x30), *(f32*)(param_3 + 0x34),
                             *(f32*)(param_2 + 0x30), *(f32*)(param_2 + 0x34)) * 0.017453294f;
    if (angle > 6.2831855f) {
        angle -= 6.2831855f;
    } else if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    f32 heading = *(f32*)(param_2 + 0x8e0);
    if (heading > 6.2831855f) {
        heading -= 6.2831855f;
    } else if (heading < 0.0f) {
        heading += 6.2831855f;
    }
    f32 diff = __builtin_fabsf(angle - heading);
    if (diff < param_1 || diff > 6.2831855f - param_1) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fce00);
#endif

extern "C" u32 FUN_002fcf10(u8* param_1) {
        u8* slot = param_1 + 0x574;
        for (s32 i = 0; i <= 9; i++, slot += 0x1c) {
            if (*(s32*)(slot + 0x10) >= 1 && CWeapon_IsFirearm(slot) != 0) {
                CPed_SetWeaponSlot(param_1, i);
                return 1;
            }
        }
        CPed_SetCurrentWeapon(param_1, 0);
        return 0;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
extern "C" void FUN_002fcf98(u8* param_1, u8* param_2) {
    void QuitEnteringCar(void*) __asm__("FUN_003021c0");
    u8* veh = *(u8**)(param_2 + 0x480);
    if (param_1 != NULL) {
        if (param_1 == (u8*)CPed_GetVehicleAnim(param_2)) {
            CPed_SetVehicleAnim(param_2, NULL);
        }
        *(f32*)(param_1 + 0x24) = -1000.0f;
    }
    if (veh != NULL && (((*(s64*)(veh + 0x48) << 0x1c) >> 0x20) & 0x1f) != 5) {
        s32 state = *(s32*)(param_2 + 0x8c4);
        if (state == 0x3d || state == 0x3b) {
            if (*(u16*)(param_2 + 0x8f2) != 0 && *(f32*)(param_2 + 0x4e4) != 0.0f) {
                u32 doorInfo[4];
                FUN_002fcc80(doorInfo, veh, *(u16*)(param_2 + 0x8f2));
                typedef void (*VtblFn)(void*, void*, u32);
                ((VtblFn)(*(void***)(veh + 0x5c))[0x70 / 4])(veh, param_2, doorInfo[0]);
                return;
            }
        } else if (state == 0x37) {
            return;
        }
        QuitEnteringCar(param_2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fcf98);
#endif

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fd098);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fd668);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fd838);

extern "C" void FUN_002fdea8(u8* param_1) {
    u32 doorInfo[4];
    u8 space[16];
    FUN_002fcc80(doorInfo, *(void**)(param_1 + 0x480), *(u16*)(param_1 + 0x8f2));
    FUN_003e1048(space, param_1, *(void**)(param_1 + 0x480), doorInfo[0]);
    u8* driver = (u8*)CVehicle_GetPassenger(*(void**)(param_1 + 0x480), 0);
    if (driver == param_1) {
        u8* veh = *(u8**)(driver + 0x480);
        u8* existing = *(u8**)(veh + 900);
        if (existing == NULL || *(s32*)(existing + 0x8a4) == 0x10) {
            CVehicle_RemovePassenger(veh, driver);
            FUN_003e11f8(space, 3);
            *(s32*)(driver + 0x8a4) = 0x12;
            SetInVehicle(driver, 0);
            CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(driver), (void*)PedSetInCarCB, driver);
        }
    }
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fdf80);

INCLUDE_ASM("asm/nonmatchings/audiomgr", func_002FE290);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_002fe7e0);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00300368);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_003005c8);

INCLUDE_ASM("asm/nonmatchings/audiomgr", func_00300810);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00300818);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00300b88);

extern "C" {
    void FUN_00301280(void) {
    }
}

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00301288);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00301500);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_003017e0);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00301a40);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00301dd8);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_003021c0);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00302430);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_003028b8);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_003033d0);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00303800);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00303f38);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00304438);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00305408);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00305978);

#ifdef NON_MATCHING
extern "C" void FUN_00305f68(void* param_1, u8* param_2) {
    f32 pos[4];
    f32 pos2[4];
    f32* src = (f32*)(param_2 + 0x30);
    pos[3] = src[3];
    pos[1] = src[1];
    pos[2] = src[2];
    pos[0] = src[0];
    FUN_00305408(param_1, param_2, pos);
    pos2[0] = pos[0];
    pos2[1] = pos[1];
    pos2[2] = pos[2];
    pos2[3] = pos[3];
    FUN_00203e90(0.5f, param_1, pos2);
    SetMoveState(param_1, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00305f68);
#endif

extern "C" {
    void FUN_00305ff8(u32 param_1) {
        D_004883A8 = param_1;
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/audiomgr", func_00306008);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00306680);

#ifdef NON_MATCHING
extern "C" u32 FUN_00306e18(void* param_1, void* param_2) {
    FUN_00306fd8(param_1, param_2, NULL);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00306e18);
#endif

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00306fd8);

INCLUDE_ASM("asm/nonmatchings/audiomgr", FUN_00307550);
