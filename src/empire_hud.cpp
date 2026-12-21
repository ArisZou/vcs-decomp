#include "common.h"
#include "CEmpireHud.h"
#include "CObject.h"
#include "CModelInfo.h"
#include "CCollision.h"

struct EmpireHudNetworkGlobal {
    u8 m_pad00[0x3C];
    u16 m_nEntityId;
};

extern "C" void EmpireHudList_TickTimer(CEmpireHudList* self) __asm__("FUN_001068b0");
extern "C" void EmpireHudList_Update(CEmpireHudList* self) __asm__("FUN_00104bb0");

extern "C" {
    CEmpireHudNetState* EmpireHudNetState_Init(CEmpireHudNetState* self, const CEmpireHudNetSource* source) __asm__("FUN_00102f18");
    CEmpireHudNetObject* EmpireHudNetObject_Init(CEmpireHudNetObject* self) __asm__("FUN_00103150");
    CEmpireHudNetObject* EmpireHudNetObject_InitWithSource(CEmpireHudNetObject* self, const CEmpireHudNetSource* source) __asm__("FUN_001031c8");
    void EmpireHudNetObject_UpdateWheelOffsets(CEmpireHudNetObject* self, CNetMarkerId markerId) __asm__("FUN_00103298");
    void EmpireHudNetObject_ProcessNetworkEvent(CEmpireHudNetObject* self, u32 senderId, s32 unused, CNetMarkerId markerId) __asm__("FUN_00103340");
    void EmpireHudNetObject_SetMarker(CEmpireHudNetObject* self, CNetMarkerId* markerId) __asm__("FUN_00103440");
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CEmpireHudNetState* EmpireHudNetState_Init(CEmpireHudNetState* self, const CEmpireHudNetSource* source) {
    FUN_00367340(self);
    void* volatile* vtableSlot = &self->m_pVtable;
    *vtableSlot = D_0048F200;
    self->m_pVtable = D_0048F1F0;

    self->m_aUnk2A0[0] = source->m_fUnk6D0;
    self->m_aUnk2A0[1] = source->m_fUnk6D4;
    self->m_aUnk2A0[2] = source->m_fUnk6CC;

    for (s32 i = 0; i < 4; i++) {
        self->m_aUnkD1[i] = (u8)(s32)source->m_aUnk560[i];
    }

    for (s32 i = 0; i < 2; i++) {
        self->m_aUnkD8[i] = source->m_aUnk670[i];
    }

    FUN_0045cebc(self->m_aUnkE8, source->m_aUnk590, sizeof(source->m_aUnk590));
    FUN_0045cebc(self->m_aUnkF8, source->m_aUnk5A0, sizeof(source->m_aUnk5A0));
    FUN_0045cebc(self->m_aUnk108, source->m_aUnk598, sizeof(source->m_aUnk598));
    FUN_0045cebc(self->m_aUnk118, source->m_aUnk540, sizeof(source->m_aUnk540));

    for (s32 i = 0; i < 4; i++) {
        FUN_00108d58(self->m_aUnk130[i], source->m_aMat440[i]);
    }

    for (s32 i = 0; i < 2; i++) {
        self->m_aUnk230[i] = source->m_aUnk574[i];
    }

    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00102f18);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CEmpireHudNetObject* EmpireHudNetObject_Init(CEmpireHudNetObject* self) {
    FUN_0038e1f8(self);
    self->m_nUnk90 = 0;
    self->m_pVtable = reinterpret_cast<void**>(D_0048F188);
    for (s32 i = 3; i >= 0; i--) {
        self->m_aUnkF8[i] = 0;
    }
    CEmpireHudObject* hudObject = static_cast<CEmpireHudObject*>(FUN_002bd148(sizeof(CEmpireHudObject)));
    self->m_pHudObject = EmpireHudObject_Init(hudObject, self);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103150);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CEmpireHudNetObject* EmpireHudNetObject_InitWithSource(CEmpireHudNetObject* self, const CEmpireHudNetSource* source) {
    FUN_0038e1f8(self);
    self->m_nUnk90 = 0;
    self->m_pVtable = reinterpret_cast<void**>(D_0048F188);
    for (s32 i = 3; i >= 0; i--) {
        self->m_aUnkF8[i] = 0;
    }
    CEmpireHudObject* hudObject = static_cast<CEmpireHudObject*>(FUN_002bd148(sizeof(CEmpireHudObject)));
    self->m_pHudObject = EmpireHudObject_Init(hudObject, self);
    FUN_00103290(self);
    CNetMarkerId markerId = self->m_markerId0A;
    void* mem = FUN_002bc730(D_007094E8, sizeof(CEmpireHudNetState));
    CEmpireHudNetState* state = EmpireHudNetState_Init(static_cast<CEmpireHudNetState*>(mem), source);
    FUN_0038f5c0(self, markerId, state);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001031c8);
#endif

#ifdef NON_MATCHING
void EmpireHudNetObject_Nop(CEmpireHudNetObject* self) __asm__("FUN_00103290");
void EmpireHudNetObject_Nop(CEmpireHudNetObject* self) {
    (void)self;
}
#else
extern "C" void FUN_00103290(CEmpireHudNetObject* self) {
    (void)self;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudNetObject_UpdateWheelOffsets(CEmpireHudNetObject* self, CNetMarkerId markerId) {
    (void)markerId;
    for (s32 i = 0; i < 4; i++) {
        if (self->m_pUnk78 == NULL) {
            u8 outBuf[16];
            CNetMarkerId id = self->m_markerId0A;
            self->m_pUnk78 = static_cast<CEmpireHudUnk78*>(FUN_0038e9f8(self, &id, outBuf));
            self->m_nUnk04 = outBuf[0];
        }
        self->m_aUnkF8[i] = self->m_pUnk78->m_aUnk118[i];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103298);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudNetObject_ProcessNetworkEvent(CEmpireHudNetObject* self, u32 senderId, s32 unused, CNetMarkerId markerId) {
    (void)unused;
    (void)markerId;
    const EmpireHudNetworkGlobal* networkGlobal = reinterpret_cast<const EmpireHudNetworkGlobal*>(D_006EDF34);
    if (senderId == networkGlobal->m_nEntityId) {
        CEmpireHudUnk78* unk78 = self->m_pUnk78;
        if (unk78 == NULL) {
            u8 outBuf[16];
            CNetMarkerId id = self->m_markerId0A;
            self->m_pUnk78 = static_cast<CEmpireHudUnk78*>(FUN_0038e9f8(self, &id, outBuf));
            self->m_nUnk04 = outBuf[0];
            unk78 = self->m_pUnk78;
        }
        void* vehicle = FUN_003e68e0(0x6F0);
        FUN_0024ebc8(vehicle, self->m_pHudObject->m_nModelIndex, unk78->m_nUnk28C);
        const CEmpireHudNetSource* source = self->m_pNetSource;
        CNetMarkerId id = self->m_markerId0A;
        void* mem = FUN_002bc730(D_007094E8, sizeof(CEmpireHudNetState));
        CEmpireHudNetState* state = EmpireHudNetState_Init(static_cast<CEmpireHudNetState*>(mem), source);
        FUN_0038f5c0(self, id, state);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103340);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudNetObject_SetMarker(CEmpireHudNetObject* self, CNetMarkerId* markerId) {
    if (self->m_pNetSource == NULL) {
        if (self != NULL) {
            typedef void (*SetMarkerVirtualFn)(CEmpireHudNetObject*, s32);
            union VtableEntry {
                void* m_pObject;
                SetMarkerVirtualFn m_pFn;
            };
            VtableEntry entry;
            entry.m_pObject = self->m_pVtable[4];
            entry.m_pFn(self, 3);
        }
    } else {
        CNetMarkerId id = *markerId;
        void* mem = FUN_002bc730(D_007094E8, sizeof(CEmpireHudNetState));
        CEmpireHudNetState* state = EmpireHudNetState_Init(static_cast<CEmpireHudNetState*>(mem), self->m_pNetSource);
        FUN_0038f5c0(self, id, state);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103440);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 EmpireHudNetObject_ProcessStateUpdate(CEmpireHudNetObject* self, CEmpireHudNetPacket* packet, CNetMarkerId* idA, CNetMarkerId* idB) {
    CNetMarkerId currentId = *self->m_pCurMarkerId;
    if ((s16)(idB->m_nSeq - currentId.m_nSeq) < 0) {
        CNetMarkerId markerId = *idA;
        CEmpireHudNetState* state = static_cast<CEmpireHudNetState*>(FUN_0038e9f8(self, &markerId, NULL));
        u32 diff[8];
        FUN_0045cfb8(diff, -1, sizeof(diff));
        EmpireHudWriteStatePacket(self, packet, state, diff);
        return 1;
    } else {
        CNetMarkerId markerA = *idA;
        CEmpireHudNetState* stateA = static_cast<CEmpireHudNetState*>(FUN_0038e9f8(self, &markerA, NULL));
        CNetMarkerId markerB = *idB;
        CEmpireHudNetState* stateB = static_cast<CEmpireHudNetState*>(FUN_0038e928(self, &markerB));
        CNetMarkerId seqA = *idA;
        CNetMarkerId seqB = *idB;
        s32 seqDelta = (s16)seqA.m_nSeq - (s16)seqB.m_nSeq;
        return EmpireHudNetObject_WriteStateDelta(self, packet, stateA, stateB, seqDelta);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001034c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 EmpireHudNetObject_WriteStateDelta(CEmpireHudNetObject* self, CEmpireHudNetPacket* packet, const CEmpireHudNetState* stateA, const CEmpireHudNetState* stateB, s32 seqDelta) {
    u32 diff[8];
    FUN_0045cfb8(diff, 0, sizeof(diff));
    EmpireHudCompareStates(self, stateA, stateB, seqDelta, diff);
    EmpireHudWriteStatePacket(self, packet, stateA, diff);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103650);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
static inline s32 EmpireHudFloatNear(f32 a, f32 b) {
    f32 delta = a - b;
    return (delta > -1.0e-6f && delta <= 1.0e-6f);
}

void EmpireHudCompareStates(CEmpireHudNetObject* self, const CEmpireHudNetState* stateA, const CEmpireHudNetState* stateB, s32 seqDelta, u32* diff) {
    (void)self;
    (void)seqDelta;

    if (diff[1] != 0) {
        diff[0] |= 0x1;
    }
    if (!EmpireHudFloatNear(stateB->m_aUnk2A0[0], stateA->m_aUnk2A0[0])) {
        diff[0] |= 0x2;
    }
    if (!EmpireHudFloatNear(stateB->m_aUnk2A0[1], stateA->m_aUnk2A0[1])) {
        diff[0] |= 0x4;
    }
    if (!EmpireHudFloatNear(stateB->m_aUnk2A0[2], stateA->m_aUnk2A0[2])) {
        diff[0] |= 0x8;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001036e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudWriteStatePacket(CEmpireHudNetObject* self, CEmpireHudNetPacket* packet, const CEmpireHudNetState* state, const u32* diff) {
    (void)self;
    u32 flags = diff[0];
    packet->WriteU32(flags);
    if (flags & 0x2) {
        packet->WriteU32(reinterpret_cast<const u32&>(state->m_aUnk2A0[0]));
    }
    if (flags & 0x4) {
        packet->WriteU32(reinterpret_cast<const u32&>(state->m_aUnk2A0[1]));
    }
    if (flags & 0x8) {
        packet->WriteU32(reinterpret_cast<const u32&>(state->m_aUnk2A0[2]));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103818);
#endif

INCLUDE_ASM("asm/nonmatchings/empire_hud", func_00103A18);

#ifdef NON_MATCHING
void EmpireHudObject_ClearSlots(CEmpireHudObject* self) __asm__("FUN_00103b90");
void EmpireHudObject_ClearSlots(CEmpireHudObject* self) {
    for (s32 slot = 9; slot >= 0; slot--) {
        self->m_aUnkD0[slot] = 0;
    }
    FUN_001072b8(self->m_pUnk88->m_pUnk50, self->m_aUnkD0);
}
#else
extern "C" void FUN_00103b90(CEmpireHudObject* self) {
    for (s32 i = 9; i >= 0; i--) {
        self->m_aUnkD0[i] = 0;
    }
    FUN_001072b8(self->m_pUnk88->m_pUnk50, self->m_aUnkD0);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CEmpireHudObject* EmpireHudObject_Init(CEmpireHudObject* self, CEmpireHudNetObject* netObj) {
    (void)netObj;
    FUN_00346d08(self);
    self->m_nType = 8;
    self->m_pVtable = D_0048F110;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103bd8);
#endif

extern "C" void FUN_00103c18(CEmpireHudObject* self) {
    self->m_pVtable = (void*)D_0048F210;
    FUN_003470f0(self);
}

#ifdef NON_MATCHING
void EmpireHud_EmptyStub(void) __asm__("func_00103C40");
void EmpireHud_EmptyStub(void) {
}
#else
extern "C" void func_00103C40(void) {
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
static inline void RotateEmpireHudFrame(CObjectPlaceable& mat, CEmpireHudFrame* frame, f32 angle) {
    if (frame != NULL) {
        if (mat.m_pMatrix != NULL && mat.m_bOwnsMatrix) {
            FUN_002c04c8(mat.m_pMatrix);
        }
        mat.m_bOwnsMatrix = 0;
        mat.m_matrix = frame->m_matrix;
        mat.m_pMatrix = &frame->m_matrix;
        CVectorPad savedPos = mat.m_matrix.pos;
        mat.m_matrix.SetRotate(angle, 0.0f, 0.0f);
        mat.m_matrix.pos = savedPos;
        if (mat.m_pMatrix != NULL) {
            *mat.m_pMatrix = mat.m_matrix;
        }
    }
}

void EmpireHudObject_ProcessUpdate(CEmpireHudObject* self) {
    CPhysical* phys = reinterpret_cast<CPhysical*>(self);
    CEmpireHudNetObject* netObj = self->m_pNetObj;

    CNetMarkerId markerId = netObj->m_markerId0A;
    markerId.m_nSeq -= D_006EDF24;
    CEmpireHudNetState* state = static_cast<CEmpireHudNetState*>(FUN_0038e9f8(netObj, &markerId, NULL));

    netObj = self->m_pNetObj;

    CObjectPlaceable mat;
    mat.m_bOwnsMatrix = 0;
    mat.m_pMatrix = NULL;

    s32 modelIndex = phys->m_nModelIndex;
    CBaseModelInfo* mi = CModelInfo::ms_modelInfoPtrs[modelIndex];
    CColModel* colModel = mi->GetColModel();
    CVehicleModelInfo* vehMi = (modelIndex < CModelInfo::ms_numModelInfos) ? reinterpret_cast<CVehicleModelInfo*>(mi) : NULL;

    CColLine* lines = colModel->GetLines();

    f32 suspMin0 = 1.0f - netObj->m_fUnkB8 / netObj->m_fUnkA8;
    f32 susp0 = (state->m_afUnk118[1] < state->m_afUnk118[0]) ? state->m_afUnk118[1] : state->m_afUnk118[0];
    f32 comp0 = (susp0 - suspMin0) / (1.0f - suspMin0);
    f32 z0 = lines[0].m_vecStart.z;
    if (comp0 > 0.0f) {
        z0 -= comp0 * netObj->m_fUnkB8;
    }
    state->m_afUnkF8[0] += (z0 - state->m_afUnkF8[0]) * 0.75f;

    f32 suspMin1 = 1.0f - netObj->m_fUnkC0 / netObj->m_fUnkB0;
    f32 susp1 = (state->m_afUnk118[3] < state->m_afUnk118[2]) ? state->m_afUnk118[3] : state->m_afUnk118[2];
    f32 comp1 = (susp1 - suspMin1) / (1.0f - suspMin1);
    f32 z1 = lines[2].m_vecStart.z;
    if (comp1 > 0.0f) {
        z1 -= comp1 * netObj->m_fUnkC0;
    }
    state->m_afUnkF8[1] += (z1 - state->m_afUnkF8[1]) * 0.75f;

    f32 steerSin = -FUN_0044a2d0(state->m_fSteerAngle);
    f32 steerCos = FUN_0044a0e0(state->m_fSteerAngle);

    CVectorPad wheelDir;
    wheelDir.x = phys->m_matrix.right.x * steerSin + phys->m_matrix.up.x * steerCos;
    wheelDir.y = phys->m_matrix.right.y * steerSin + phys->m_matrix.up.y * steerCos;
    wheelDir.z = phys->m_matrix.right.z * steerSin + phys->m_matrix.up.z * steerCos;

    if (state->m_aUnkD1[0] > 0 || state->m_aUnkD1[1] > 0) {
        CVector wheelOffset;
        wheelOffset.x = 0.0f;
        wheelOffset.y = (lines[0].m_vecStart.y + lines[1].m_vecStart.y) * 0.5f;
        f32 minF8 = (netObj->m_aUnkF8[1] < netObj->m_aUnkF8[0]) ? netObj->m_aUnkF8[1] : netObj->m_aUnkF8[0];
        wheelOffset.z = (lines[0].m_vecStart.z - minF8 * netObj->m_fUnkB8) - vehMi->m_wheelScale * 0.5f;

        CVectorPad velSum;
        velSum.x = phys->m_vecMoveSpeed.x + phys->m_vecMoveFriction.x;
        velSum.y = phys->m_vecMoveSpeed.y + phys->m_vecMoveFriction.y;
        velSum.z = phys->m_vecMoveSpeed.z + phys->m_vecMoveFriction.z;

        CVectorPad ptVel;
        ptVel.x = (velSum.y * wheelOffset.z - velSum.z * wheelOffset.y) + phys->m_vecFrictionMoveSpeed.x + phys->m_vecTurnSpeed.x;
        ptVel.y = (-velSum.x * wheelOffset.z) + phys->m_vecFrictionMoveSpeed.y + phys->m_vecTurnSpeed.y;
        ptVel.z = (velSum.x * wheelOffset.y) + phys->m_vecFrictionMoveSpeed.z + phys->m_vecTurnSpeed.z;

        f32 wheelRot = FUN_003e6b68(vehMi->m_wheelScale * 0.5f, 0, &wheelDir.x, &ptVel.x);
        state->m_afUnk108[0] = wheelRot;
        state->m_afUnkE8[0] += wheelRot * D_004CD110;
    }

    RotateEmpireHudFrame(mat, netObj->m_pFrameEC, state->m_aUnk2A0[2]);
    RotateEmpireHudFrame(mat, netObj->m_pFrameF0, state->m_aUnk2A0[0]);
    RotateEmpireHudFrame(mat, netObj->m_pFrameF4, state->m_aUnk2A0[1]);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00103c48);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CEmpireHudList* EmpireHudList_Init(CEmpireHudList* self) {
    self->m_pVtable = D_0048F378;
    self->m_pBegin = NULL;
    self->m_pEnd = NULL;
    self->m_pCap = NULL;
    self->m_nUnk1C = 0;
    self->m_nUnk28 = 0;
    self->m_fScaleY = 1.0f;
    self->m_fScaleX = 1.0f;
    FUN_003a57c8(D_00499148);

    for (s32 i = 0; i < 10; i++) {
        EmpireHudEntry* entry = static_cast<EmpireHudEntry*>(FUN_002bd148(sizeof(EmpireHudEntry)));
        entry->m_nUnk00 = 0;
        entry->m_nX = 0;
        entry->m_nY = 0;
        entry->m_nW = 0;
        entry->m_nH = 0;
        entry->m_nUnk14 = 0;
        FUN_00470e40(&entry->m_cUnk18, 0x7F, 0x7F, 0x7F, 0x7F);
        FUN_00470e40(&entry->m_cUnk1C, 0, 0, 0, 0xFF);
        entry->m_pSubBegin = NULL;
        entry->m_pSubEnd = NULL;
        entry->m_pSubCap = NULL;

        self->Vec()->PushBack(entry);
    }

    EmpireHudList_Clear(self);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104720);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudList_Clear(CEmpireHudList* self) {
    for (u32 i = 0; i < self->Vec()->Size(); i++) {
        EmpireHudEntry* entry = self->Vec()->At(i);
        EmpireHudSubEntry* begin = entry->m_pSubBegin;
        EmpireHudSubEntry* end = entry->m_pSubEnd;
        for (EmpireHudSubEntry* sub = begin; sub != end; sub++) {
            if (sub->m_pStr04 != static_cast<void*>(D_004CD030)) {
                FUN_002bc9f8(FUN_002bb658(), sub->m_pStr04);
            }
        }
        entry->m_pSubEnd = begin;
        self->Vec()->At(i)->m_nUnk00 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104988);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudList_Render(CEmpireHudList* self) {
    for (u32 i = 0; i < self->Vec()->Size(); i++) {
        EmpireHudList_RenderEntry(self, self->Vec()->At(i));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104af8);
#endif

#ifdef NON_MATCHING
void EmpireHudList_Update(CEmpireHudList* self) {
    EmpireHudList_TickTimer(self);
}
#else
extern "C" void FUN_001068b0(CEmpireHudList* self);
extern "C" void FUN_00104bb0(CEmpireHudList* self) {
    FUN_001068b0(self);
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudList_RenderEntry(CEmpireHudList* self, EmpireHudEntry* entry) {
    if (entry->m_nUnk00 == 0) {
        return;
    }

    CRect rect;
    FUN_0017a818(
        &rect,
        static_cast<f32>(entry->m_nX),
        static_cast<f32>(entry->m_nY),
        static_cast<f32>(entry->m_nX + entry->m_nW),
        static_cast<f32>(entry->m_nY + entry->m_nH)
    );
    FUN_003f4000(1);
    FUN_003f3c30();
    FUN_003f43b8(1, &entry->m_cUnk1C);
    FUN_003f4450(1, &entry->m_cUnk18);
    FUN_003f4050(&rect);
    FUN_003f3d10(const_cast<void*>(static_cast<const void*>(D_00499158)), 0, 0);

    for (EmpireHudSubEntry* sub = entry->m_pSubBegin; sub != entry->m_pSubEnd; sub++) {
        FUN_003f4000(sub->m_nUnk18);
        FUN_003f40b0(sub->m_fUnk1C);
        FUN_003f4020(&sub->m_cUnk20);
        FUN_003f41e0(sub->m_nUnk14);
        FUN_00175408(
            static_cast<s32>(static_cast<f32>(entry->m_nX) * self->m_fScaleX),
            static_cast<s32>(static_cast<f32>(entry->m_nY) * self->m_fScaleY),
            static_cast<s32>(static_cast<f32>(entry->m_nW) * self->m_fScaleX),
            static_cast<s32>(static_cast<f32>(entry->m_nH) * self->m_fScaleY)
        );
        EmpireHudList_RenderSubEntryBackground(self, entry, sub);
        EmpireHudList_RenderSubEntry(self, entry, sub);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104bd0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudList_RenderSubEntryBackground(CEmpireHudList* self, EmpireHudEntry* entry, EmpireHudSubEntry* sub) {
    CRect rect;
    FUN_0017a818(
        &rect,
        static_cast<f32>(entry->m_nX),
        static_cast<f32>(entry->m_nY),
        static_cast<f32>(entry->m_nX + entry->m_nW),
        static_cast<f32>(entry->m_nY + entry->m_nH)
    );

    CRect textRect;
    FUN_0017a7e8(&textRect);
    textRect.left = 0.0f;
    textRect.right = 0.0f;
    textRect.top = static_cast<f32>(entry->m_nY + sub->m_nUnk10);
    textRect.bottom = textRect.top + FUN_003f4138();

    if (D_0048A2A0 == NULL) {
        D_0048A2A0 = FUN_003fb340(FUN_002bd148(0x1388));
    }
    void* text = FUN_003fb1a8(D_0048A2A0, sub->m_pStr04);

    if (sub->m_nUnk24 == 1) {
        textRect.left = static_cast<f32>(sub->m_nUnk0C + entry->m_nX);
        if (sub->m_nCount29 == 0) {
            textRect.right = textRect.left + static_cast<f32>(FUN_003f4280(text, 0, 0, &rect, 1));
        } else {
            u16 buf[256];
            EmpireHudList_FormatText(self, text, buf, sub);
            textRect.right = textRect.left + static_cast<f32>(FUN_003f4280(buf, 0, 0, &rect, 1));
        }
    } else if (sub->m_nUnk24 == 2) {
        textRect.left = static_cast<f32>(entry->m_nX);
        textRect.right = textRect.left + static_cast<f32>(entry->m_nW);
    }

    if (textRect.right != 0.0f) {
        EmpireHudList_DrawPaddedRect(self, &textRect, 2, &sub->m_cUnk25);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104d70);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudList_RenderSubEntry(CEmpireHudList* self, EmpireHudEntry* entry, EmpireHudSubEntry* sub) {
    if (sub->m_nUnk2C != 0) {
        EmpireHudList_RenderSubEntrySprite(self, entry, sub);
        return;
    }
    if (sub->m_nCount29 == 0) {
        if (D_0048A2A0 == NULL) {
            D_0048A2A0 = FUN_003fb340(FUN_002bd148(0x1388));
        }
        void* text = FUN_003fb1a8(D_0048A2A0, sub->m_pStr04);
        FUN_003f3d10(text, sub->m_nUnk0C + entry->m_nX, sub->m_nUnk10 + entry->m_nY);
    } else {
        if (D_0048A2A0 == NULL) {
            D_0048A2A0 = FUN_003fb340(FUN_002bd148(0x1388));
        }
        void* text = FUN_003fb1a8(D_0048A2A0, sub->m_pStr04);
        u16 buf[256];
        EmpireHudList_FormatText(self, text, buf, sub);
        FUN_003f3d10(buf, sub->m_nUnk0C + entry->m_nX, sub->m_nUnk10 + entry->m_nY);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00104f88);
#endif

#ifdef NON_MATCHING
void EmpireHudList_FormatText(CEmpireHudList* self, void* format, void* outBuf, EmpireHudSubEntry* sub) {
    s32 args[6];
    for (s32 i = 0; i < 6; i++) {
        args[i] = (i < sub->m_nCount29) ? sub->m_aUnk34[i] : -1;
    }
    FUN_003af9b8(format, args[0], args[1], args[2], args[3], args[4], args[5], reinterpret_cast<s32>(outBuf));
}
#else
extern "C" void FUN_001050a0(void* self, void* a1, s32 a2, EmpireHudSubEntry* sub) {
    s32 args[6];
    for (s32 i = 0; i < 6; i++) {
        if (i < sub->m_nCount29) {
            args[i] = sub->m_aUnk34[i];
        } else {
            args[i] = -1;
        }
    }
    FUN_003af9b8(a1, args[0], args[1], args[2], args[3], args[4], args[5], a2);
}
#endif

extern "C" void FUN_00105118(CEmpireHudList* self, u32 index, s32 x, s32 y) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_nX = x;
    e->m_nY = y;
}
__asm__(".balign 8\n");

extern "C" void FUN_00105170(CEmpireHudList* self, u32 index, s32 w, s32 h) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_nW = w;
    e->m_nH = h;
}
__asm__(".balign 8\n");

extern "C" void FUN_001051c8(CEmpireHudList* self, u32 index, const CRGBA* color) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_cUnk18 = *color;
}
__asm__(".balign 8\n");

extern "C" void FUN_00105228(CEmpireHudList* self, u32 index, const CRGBA* color) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_cUnk1C = *color;
}
__asm__(".balign 8\n");

extern "C" void FUN_00105288(CEmpireHudList* self, u32 index, s32 v) {
    EmpireHudEntry* e = self->GetEntry(index);
    e->m_nUnk00 = v;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 EmpireHudList_AddSubEntrySprite(
    CEmpireHudList* self,
    u32 index,
    const CEmpireHudString* str,
    s32 x,
    s32 y,
    s32 spriteId,
    s16 width,
    s16 height)
{
    EmpireHudEntry* entry = self->Vec()->At(index);

    EmpireHudSubEntry sub;
    sub.m_nUnk00 = 0;
    sub.m_pStr04 = static_cast<void*>(D_004CD030);
    sub.m_nId = 0;
    sub.m_nUnk0C = 0;
    sub.m_nUnk10 = 0;
    sub.m_nUnk14 = 0;
    sub.m_nUnk18 = 1;
    sub.m_fUnk1C = 1.0f;
    FUN_00470e40(&sub.m_cUnk20, 0xFF, 0xFF, 0xFF, 0xFF);
    sub.m_nUnk24 = 0;
    FUN_00470e40(&sub.m_cUnk25, 0xFF, 0, 0, 0x40);
    sub.m_nCount29 = 0;
    sub.m_nUnk2C = 0;
    sub.m_nUnk30 = 0;
    sub.m_nUnk32 = 0;

    sub.m_nId = static_cast<s32>(self->m_nUnk1C++);
    FUN_0046fe48(&sub, str->m_pData, str->m_nUnk00);
    sub.m_nUnk0C = x;
    sub.m_nUnk10 = y;
    sub.m_nUnk2C = spriteId;
    sub.m_nUnk30 = width;
    sub.m_nUnk32 = height;

    entry->PushBackSub(sub);

    s32 id = sub.m_nId;
    if (sub.m_pStr04 != static_cast<void*>(D_004CD030)) {
        FUN_002bc9f8(FUN_002bb658(), sub.m_pStr04);
    }
    return id;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001052d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 EmpireHudList_AddSubEntryText(
    CEmpireHudList* self,
    u32 index,
    const CEmpireHudString* str,
    s32 x,
    s32 y,
    s8 argCount,
    s32 arg0,
    s32 arg1,
    s32 arg2,
    s32 arg3,
    s32 arg4,
    s32 arg5)
{
    EmpireHudEntry* entry = self->Vec()->At(index);

    EmpireHudSubEntry sub;
    sub.m_nUnk00 = 0;
    sub.m_pStr04 = static_cast<void*>(D_004CD030);
    sub.m_nId = 0;
    sub.m_nUnk0C = 0;
    sub.m_nUnk10 = 0;
    sub.m_nUnk14 = 0;
    sub.m_nUnk18 = 1;
    sub.m_fUnk1C = 1.0f;
    FUN_00470e40(&sub.m_cUnk20, 0xFF, 0xFF, 0xFF, 0xFF);
    sub.m_nUnk24 = 0;
    FUN_00470e40(&sub.m_cUnk25, 0xFF, 0, 0, 0x40);
    sub.m_nCount29 = 0;
    sub.m_nUnk2C = 0;
    sub.m_nUnk30 = 0;
    sub.m_nUnk32 = 0;

    sub.m_nId = static_cast<s32>(self->m_nUnk1C++);
    sub.m_nCount29 = argCount;
    sub.m_aUnk34[0] = arg0;
    sub.m_aUnk34[1] = arg1;
    sub.m_aUnk34[2] = arg2;
    sub.m_aUnk34[3] = arg3;
    sub.m_aUnk34[4] = arg4;
    sub.m_aUnk34[5] = arg5;
    FUN_0046fe48(&sub, str->m_pData, str->m_nUnk00);
    sub.m_nUnk0C = x;
    sub.m_nUnk10 = y;

    entry->PushBackSub(sub);

    s32 id = sub.m_nId;
    if (sub.m_pStr04 != static_cast<void*>(D_004CD030)) {
        FUN_002bc9f8(FUN_002bb658(), sub.m_pStr04);
    }
    return id;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001059b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudList_ClearSubEntries(CEmpireHudList* self, u32 index) {
    EmpireHudEntry* entry = self->GetEntry(index);
    EmpireHudSubEntry* sub = entry->m_pSubBegin;
    EmpireHudSubEntry* end = entry->m_pSubEnd;
    if (sub != end) {
        do {
            if (sub->m_pStr04 != static_cast<void*>(D_004CD030)) {
                FUN_002bc9f8(FUN_002bb658(), sub->m_pStr04);
            }
            sub++;
        } while (sub != end);
    }
    entry->m_pSubEnd = entry->m_pSubBegin;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001060a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
EmpireHudFindResult EmpireHudList_FindSubEntry(CEmpireHudList* self, s32 id) {
    EmpireHudFindResult res;
    EmpireHudEntryVec* vec = self->Vec();
    if (vec->Size() != 0) {
        u32 i = 0;
        do {
            EmpireHudEntry* entry = vec->At(i);
            EmpireHudSubEntry* sub = entry->m_pSubBegin;
            EmpireHudSubEntry* end = entry->m_pSubEnd;
            for (; sub != end; sub++) {
                if (sub->m_nId == id) {
                    res.m_pSub = sub;
                    res.m_nIndex = i;
                    return res;
                }
            }
            i++;
        } while (i < vec->Size());
    }
    return res;
}

extern "C" void FUN_00106250(CEmpireHudList* self, s32 id, const CRGBA* color) {
    EmpireHudFindResult res = EmpireHudList_FindSubEntry(self, id);
    res.m_pSub->m_cUnk20 = *color;
}

extern "C" void FUN_00106298(CEmpireHudList* self, s32 id, f32 val) {
    EmpireHudFindResult res = EmpireHudList_FindSubEntry(self, id);
    res.m_pSub->m_fUnk1C = val;
}

extern "C" void FUN_001062d0(CEmpireHudList* self, s32 id, s32 val) {
    EmpireHudFindResult res = EmpireHudList_FindSubEntry(self, id);
    res.m_pSub->m_nUnk18 = val;
}

extern "C" void FUN_00106310(CEmpireHudList* self, s32 id, s32 val) {
    EmpireHudFindResult res = EmpireHudList_FindSubEntry(self, id);
    res.m_pSub->m_nUnk14 = val;
}

extern "C" void FUN_00106350(CEmpireHudList* self, s32 id, s32 a, s32 b) {
    EmpireHudFindResult res = EmpireHudList_FindSubEntry(self, id);
    res.m_pSub->m_nUnk10 = b;
    res.m_pSub->m_nUnk0C = a;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106168);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106250);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106298);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001062d0);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106310);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106350);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudList_RemoveSubEntry(CEmpireHudList* self, s32 id) {
    EmpireHudFindResult res = EmpireHudList_FindSubEntry(self, id);
    EmpireHudEntry* entry = self->GetEntry(res.m_nIndex);
    EmpireHudSubEntry* dst = res.m_pSub;
    EmpireHudSubEntry* src = dst + 1;
    EmpireHudSubEntry* end = entry->m_pSubEnd;
    if (src != end) {
        s32 count = static_cast<s32>(end - src);
        while (count > 0) {
            FUN_0046fe48(dst, src->m_pStr04, src->m_nUnk00);
            dst->m_nId = src->m_nId;
            dst->m_nUnk0C = src->m_nUnk0C;
            dst->m_nUnk10 = src->m_nUnk10;
            dst->m_nUnk14 = src->m_nUnk14;
            dst->m_nUnk18 = src->m_nUnk18;
            dst->m_fUnk1C = src->m_fUnk1C;
            dst->m_cUnk20 = src->m_cUnk20;
            dst->m_nUnk24 = src->m_nUnk24;
            dst->m_cUnk25 = src->m_cUnk25;
            dst->m_nCount29 = src->m_nCount29;
            dst->m_nUnk2C = src->m_nUnk2C;
            dst->m_nUnk30 = src->m_nUnk30;
            dst->m_nUnk32 = src->m_nUnk32;
            for (s32 i = 0; i < 6; i++) {
                dst->m_aUnk34[i] = src->m_aUnk34[i];
            }
            dst++;
            src++;
            count--;
        }
    }
    entry->m_pSubEnd--;
    if (entry->m_pSubEnd->m_pStr04 != static_cast<void*>(D_004CD030)) {
        FUN_002bc9f8(FUN_002bb658(), entry->m_pSubEnd->m_pStr04);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001063a0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00106570(CEmpireHudList* self, s32 id, s8 a, const CRGBA* color) {
    EmpireHudFindResult res = EmpireHudList_FindSubEntry(self, id);
    res.m_pSub->m_nUnk24 = a;
    res.m_pSub->m_cUnk25 = *color;
}

void EmpireHudList_DrawPaddedRect(CEmpireHudList* self, const CRect* rect, s32 pad, const CRGBA* rgba) {
    (void)self;
    CRect paddedRect;
    CRGBA col;
    f32 fpad = static_cast<f32>(pad);
    FUN_002bf1d8(rect->left - fpad, rect->bottom + fpad, rect->right + fpad, rect->top - fpad, &paddedRect);
    FUN_003287d8(&col, rgba->r, rgba->g, rgba->b, rgba->a);
    FUN_003e0b10(&paddedRect, &col, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106570);

INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001065d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudList_RenderSubEntrySprite(CEmpireHudList* self, EmpireHudEntry* entry, EmpireHudSubEntry* sub) {
    (void)self;
    FUN_003a5b40();
    s32 slot = FUN_003a5830(D_00499148);
    FUN_003a5ad8(slot);

    CSprite2d sprite;
    FUN_003dfb58(&sprite);

    CRect rect;
    s32 x = sub->m_nUnk0C + entry->m_nX;
    s32 y = sub->m_nUnk10 + entry->m_nY;
    s16 w = sub->m_nUnk30;
    s16 h = sub->m_nUnk32;
    FUN_002bf1d8(static_cast<f32>(x), static_cast<f32>(y), static_cast<f32>(x + w), static_cast<f32>(y + h), &rect);

    FUN_003dfbc8(&sprite, static_cast<char*>(sub->m_pStr04));

    CRGBA col;
    FUN_003287d8(&col, sub->m_cUnk20.r, sub->m_cUnk20.g, sub->m_cUnk20.b, sub->m_cUnk20.a);
    FUN_003dff20(&sprite, &rect, &col);
    FUN_003a5b68();
    FUN_003dfb68(&sprite, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106658);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00106768(CEmpireHudList* self, s32 id, s16 a, s16 b) {
    EmpireHudFindResult res = EmpireHudList_FindSubEntry(self, id);
    res.m_pSub->m_nUnk32 = b;
    res.m_pSub->m_nUnk30 = a;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_00106768);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void EmpireHudList_LoadTxd(CEmpireHudList* self) {
    if (self->m_nUnk28 == 0) {
        s32 txdSlot = FUN_003a5830(D_00499148);
        CEmpireHudString str;
        str.m_nUnk00 = 0;
        str.m_pData = static_cast<void*>(D_004CD030);
        FUN_00470d40(&str, D_00499160);
        s32 file = FUN_002206f0(static_cast<char*>(str.m_pData));
        s32 size = FUN_00220750(file);
        FUN_003cc030(size);
        void* buf = FUN_002bc730(D_0051F420, size);
        FUN_00220778(file, buf, size);
        FUN_00220710(file);
        FUN_003a5f60(buf, txdSlot);
        if (str.m_pData != static_cast<void*>(D_004CD030)) {
            FUN_002bc9f8(FUN_002bb658(), str.m_pData);
        }
    } else {
        self->m_nUnk28 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire_hud", FUN_001067b8);
#endif

#ifdef NON_MATCHING
void EmpireHudList_TickTimer(CEmpireHudList* self) {
    s32 timer = self->m_nUnk28;
    if (timer == 1) {
        self->m_nUnk28 = 0;
        s32 slot = FUN_003a5830(D_00499148);
        FUN_003a5a30(slot);
    } else if (timer >= 2) {
        self->m_nUnk28 = timer - 1;
    }
}
#else
extern "C" void FUN_001068b0(CEmpireHudList* self) {
    s32 v = self->m_nUnk28;
    if (v == 1) {
        self->m_nUnk28 = 0;
        s32 slot = FUN_003a5830(D_00499148);
        FUN_003a5a30(slot);
    } else if (v >= 2) {
        self->m_nUnk28 = v - 1;
    }
}
__asm__(".balign 8\n");
#endif

extern "C" void FUN_00106908(CEmpireHudList* self) {
    self->m_nUnk28 = 5;
}
__asm__(".balign 8\n");
