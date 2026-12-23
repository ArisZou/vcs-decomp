#include "common.h"
#include "CVector.h"
#include "CMatrix.h"
#include "CEntity.h"
#include "CPhysical.h"
#include "CModelInfo.h"
#include "CCollision.h"
#include "CBoat.h"
#include "CCamera.h"
#include "CTimer.h"
#include "CTimeCycle.h"
#include "CRubbish.h"
#include "RwTexture.h"
#include "General.h"

struct cBuoyancy {
    f32 m_fVolumeUnderWater; // 0x00
    u32 pad04[3];            // 0x04..0x0F
    CVectorPad m_position;   // 0x10..0x1F
    CMatrix m_matrix;        // 0x20..0x5F
    void* m_pAttachMatrix;   // 0x60
    u32 pad64;               // 0x64
    u64 m_bOwnsAttachedMatrix : 1; // 0x68
    u32 pad6C;               // 0x6C
    CVectorPad m_positionZ;  // 0x70..0x7F
    CVectorPad m_impulsePoint; // 0x80..0x8F
    f32 m_waterlevel;        // 0x90
    f32 m_buoyancy;          // 0x94
    u32 pad98[2];            // 0x98..0x9F
    CVectorPad m_dimMax;     // 0xA0..0xAF
    CVectorPad m_dimMin;     // 0xB0..0xBF
    f32 m_numSteps;          // 0xC0
    s32 m_haveVolume;        // 0xC4
    CVector m_step;          // 0xC8..0xD3
    CVector m_stepRatio;     // 0xD4..0xDF
    s32 m_isBoat;            // 0xE0
};

extern "C" {
    extern COneSheet aRubbishSheets[] __asm__("D_00746D00");
    extern COneSheet EndEmptyList __asm__("D_00747600");
    extern COneSheet StartEmptyList __asm__("D_00747648");
    extern COneSheet StartStaticsList __asm__("D_00747690");
    extern COneSheet EndStaticsList __asm__("D_007476D8");
    extern COneSheet StartMoversList __asm__("D_00747720");
    extern COneSheet EndMoversList __asm__("D_00747768");
    extern f32 aRubbishAnimations[3][34] __asm__("D_00488C70");
    extern RwIm3DVertexStub TempBufferRenderVertices[] __asm__("D_00709650");
    extern s16 TempBufferRenderIndexList[] __asm__("D_0070C650");
    extern s32 TempBufferIndicesStored __asm__("D_0070CE50");
    extern s32 TempBufferVerticesStored __asm__("D_0070CE54");
    extern RwTexture* gpRubbishTexture[] __asm__("D_006F4010");
    extern s16 RubbishIndexList[] __asm__("D_006F4020");
    extern s32 bRubbishInvisible __asm__("D_004CD5B0");
    extern s32 RubbishVisibility __asm__("D_004CD5B4");
}

extern "C" {
    extern u8 D_006F3DB8[];
    extern cBuoyancy mod_Buoyancy __asm__("D_006F3F20");
    extern s32 D_004CD5B0;
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern void** ms_modelInfoPtrs __asm__("D_00486518");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern f32 D_00488C64;
    extern f32 D_00488C68;
    extern s32 D_006F3F10;
    extern f32 D_006F3EF0;
    extern f32 D_006F3EF4;
    extern f32 D_006F3EF8;
    extern f32 D_006F3F00;
    extern f32 D_006F3F04;
    extern f32 D_006F3F08;
    extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
    extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
    extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
    extern s32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern f32 Wind __asm__("D_004CD2A4");
    extern f32 TheCamera_Orientation __asm__("D_006F4CB8");
    extern s32 D_004CD5B4;
    extern u8* D_00486838;
    extern f32 D_00488C70[];
    extern f32 D_00488CB4[];
    extern void* D_006F4010[];
    extern s16 D_006F4020[];
    extern s16 D_006F4022;
    extern s16 D_006F4024;
    extern s16 D_006F4026;
    extern s16 D_006F4028;
    extern s16 D_006F402A;
    extern const char D_004B8D68[];
    extern const char D_004B8D78[];
    extern const char D_004B8D88[];
    extern const char D_004B8D98[];
    extern const char D_004B8DA8[];
    extern u8 D_00746D00[];
    extern u8 D_00747600[];
    extern u8 D_00747648[];
    extern u8 D_00747690[];
    extern u8 D_007476D8[];
    extern u8 D_00747720[];
    extern u8 D_00747768[];
    extern u8* D_00747688;
    extern u8* D_0074768C;
    extern u8* D_00747640;
    extern u8* D_00747644;
    extern u8* D_007476D0;
    extern u8* D_007476D4;
    extern u8* D_00747718;
    extern u8* D_0074771C;
    extern u8* D_00747760;
    extern u8* D_00747764;
    extern u8* D_007477A8;
    extern u8* D_007477AC;
    extern u8 D_00709650[];
    extern s16 D_0070C650[];
    extern s32 D_0070CE50;
    extern s32 D_0070CE54;

    void* FUN_002bb740(void* self);
    void FUN_002bb768(void* self, void* buf, s32 size, s32 unk);
    void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
    s32 FUN_0026ee50(f32 x, f32 y, f32 z, f32* outWaterLevel, s32 checkWaves);
    void GetWaterNormal(f32 x, f32 y, CVectorPad* outNormal) __asm__("FUN_0026f1a8");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* ent) __asm__("FUN_00472688");
    void FUN_00347e78(f32 fx, f32 fy, f32 fz, f32 px, f32 py, f32 pz, void* phys);
    void FUN_0024a150(CVectorPad* outPos);
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 GameSin(f32 angle) __asm__("FUN_0044a2d0");
    f32 GameCos(f32 angle) __asm__("FUN_0044a0e0");
    f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_001967f8");
    u16 CCullZones_FindAttributesForCoors(const CVectorPad* pos, s32* wanted) __asm__("FUN_0040cff0");
    s32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    void RwRenderStateSet(s32 state, s32 value) __asm__("FUN_00175198");
    void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
    void* CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
    void CTxdStore_SetCurrentTxd(void* txd) __asm__("FUN_003a5ad8");
    void* RwTextureRead(const char* name, s32 flags) __asm__("FUN_00346c80");
    void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
    s32 RwIm3DTransform(void* verts, s32 count, void* mat, s32 flags) __asm__("FUN_002fbfa8");
    void RwIm3DRenderIndexedPrimitive(s32 primType, void* indices, s32 count) __asm__("FUN_002fc2e8");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");
}

#ifdef NON_MATCHING
struct CWaterDataBuffer {
    u8 m_pad00[0x12C];      // 0x000..0x12B
    s32 m_bInitialised;     // 0x12C
    void* m_pBuffer;        // 0x130
};

extern "C" {
    void* CWaterDataBuffer_Construct(CWaterDataBuffer* self) __asm__("FUN_00369370");
    void CWaterDataBuffer_Initialise(CWaterDataBuffer* self) __asm__("FUN_003693a0");
    void CWaterDataBuffer_StaticInit(s32 init, s32 prio) __asm__("FUN_00369400");
    void FUN_00369400(s32 init, s32 prio);
}

extern "C" void* CWaterDataBuffer_Construct(CWaterDataBuffer* self) {
    FUN_002bb740(self);
    self->m_bInitialised = 0;
    self->m_pBuffer = NULL;
    return self;
}

extern "C" void CWaterDataBuffer_Initialise(CWaterDataBuffer* self) {
    if (self->m_pBuffer == NULL) {
        const s32 bufferSize = 0x7D000;
        void* buf = OperatorNewArray(bufferSize);
        self->m_pBuffer = buf;
        FUN_002bb768(self, buf, bufferSize, 0);
        self->m_bInitialised = 1;
    }
}

extern "C" void CWaterDataBuffer_StaticInit(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        CWaterDataBuffer_Construct(reinterpret_cast<CWaterDataBuffer*>(D_006F3DB8));
    }
}
#else
extern "C" void* FUN_00369370(void* self) {
    FUN_002bb740(self);
    *(s32*)((u8*)self + 0x12C) = 0;
    *(s32*)((u8*)self + 0x130) = 0;
    return self;
}

extern "C" void FUN_003693a0(void* self) {
    if (*(s32*)((u8*)self + 0x130) == 0) {
        void* buf = OperatorNewArray(0x7D000);
        *(void**)((u8*)self + 0x130) = buf;
        FUN_002bb768(self, buf, 0x7D000, 0);
        *(s32*)((u8*)self + 0x12C) = 1;
    }
}

extern "C" void FUN_00369400(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        FUN_00369370(D_006F3DB8);
    }
}
#endif

#ifdef NON_MATCHING
extern "C" void CWaterLevel_InitStatic(void) __asm__("FUN_00369430");
extern "C" void CWaterLevel_InitStatic(void) {
    FUN_00369400(1, 0xFFFF);
}
#else
extern "C" void FUN_00369430(void) {
    FUN_00369400(1, 0xFFFF);
}
#endif

extern "C" {
    s32 cBuoyancy_ProcessBuoyancy(f32 buoyancy, cBuoyancy* self, CPhysical* entity, CVectorPad* outPoint, CVector* outImpulse) __asm__("FUN_00369450");
    void cBuoyancy_PreCalcSetup(f32 buoyancy, cBuoyancy* self, CPhysical* entity) __asm__("FUN_00369630");
    void cBuoyancy_SimpleCalcBuoyancy(cBuoyancy* self) __asm__("FUN_00369db0");
    s32 cBuoyancy_CalcBuoyancyForce(cBuoyancy* self, CPhysical* entity, CVectorPad* outPoint, CVector* outImpulse) __asm__("FUN_00369950");
    void cBuoyancy_FindWaterLevel(cBuoyancy* self, CVectorPad* posZ, CVectorPad* waterLevel, s32* waterPos) __asm__("FUN_00369a80");
    void cBuoyancy_FindWaterLevelNorm(cBuoyancy* self, CVectorPad* posZ, CVectorPad* waterLevel, s32* waterPos, CVectorPad* outNormal) __asm__("FUN_00369bd8");
    f32 cBuoyancy_SimpleSumBuoyancyData(cBuoyancy* self, CVectorPad* waterLevel) __asm__("FUN_00369ee8");
    s32 cBuoyancy_ProcessBuoyancyBoat(f32 buoyancy, cBuoyancy* self, CBoat* boat, CVectorPad* outPoint, CVector* outImpulse, s32 noTurnForce) __asm__("FUN_0036a090");
    void CColTrianglePlane_Set(CColTrianglePlane* plane, const s16* verts, const CColTriangle* tri) __asm__("FUN_0036aa30");
    void CRubbish_Init(void) __asm__("FUN_0036ae10");
    s32 CWaterLevel_GetWaterLevel(f32 x, f32 y, f32 z, f32* outWaterLevel, s32 checkWaves) __asm__("FUN_0026ee50");
    void CPhysical_ApplyTurnForce(f32 fx, f32 fy, f32 fz, f32 px, f32 py, f32 pz, CPhysical* self) __asm__("FUN_00347e78");
    void FindPlayerCoors(CVectorPad* out) __asm__("FUN_0024a150");

    // Legacy declarations used by the remaining wrappers in this unit.
    void FUN_00369630(f32 buoyancy, cBuoyancy* self, u8* entity);
    void FUN_00369db0(cBuoyancy* self);
    s32 FUN_00369950(cBuoyancy* self, u8* entity, CVectorPad* outPoint, CVector* outImpulse);
    void FUN_00369bd8(cBuoyancy* self, CVectorPad* posZ, CVectorPad* waterLevel, s32* waterPos, CVectorPad* outNormal);
    f32 FUN_00369ee8(cBuoyancy* self, CVectorPad* pt);
    void FUN_0036c0c0(u8* node, u8* head);
    void FUN_0036c0e0(u8* node);
    void FUN_0036a9d8(s32 init, s32 prio);
}

#ifdef NON_MATCHING
extern "C" s32 cBuoyancy_ProcessBuoyancy(f32 buoyancy, cBuoyancy* self, CPhysical* entity, CVectorPad* outPoint, CVector* outImpulse) {
    const CVectorPad& pos = entity->GetPosition();
    if (!FUN_0026ee50(pos.x, pos.y, pos.z, &self->m_waterlevel, entity->m_bIsInWater ? 1 : 0)) {
        return 0;
    }
    self->m_matrix = entity->GetMatrix();
    if (self->m_pAttachMatrix != NULL) {
        CMatrix* attach = static_cast<CMatrix*>(self->m_pAttachMatrix);
        attach->right.x = self->m_matrix.right.x;
        attach->right.y = self->m_matrix.right.y;
        attach->right.z = self->m_matrix.right.z;
        attach->up.x = self->m_matrix.up.x;
        attach->up.y = self->m_matrix.up.y;
        attach->up.z = self->m_matrix.up.z;
        attach->at.x = self->m_matrix.at.x;
        attach->at.y = self->m_matrix.at.y;
        attach->at.z = self->m_matrix.at.z;
        attach->pos.x = self->m_matrix.pos.x;
        attach->pos.y = self->m_matrix.pos.y;
        attach->pos.z = self->m_matrix.pos.z;
    }
    cBuoyancy_PreCalcSetup(buoyancy, self, entity);
    cBuoyancy_SimpleCalcBuoyancy(self);
    f32 res = (f32)cBuoyancy_CalcBuoyancyForce(self, entity, outPoint, outImpulse);
    if (self->m_isBoat == 0 && res == 0.0f) {
        return 0;
    }
    return 1;
}

extern "C" void cBuoyancy_PreCalcSetup(f32 buoyancy, cBuoyancy* self, CPhysical* entity) {
    CVehicleModelInfo* vehicleModelInfo = NULL;
    if (entity->IsVehicle()) {
        s16 modelIndex = entity->m_nModelIndex;
        if (modelIndex < CModelInfo::ms_numModelInfos) {
            vehicleModelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[modelIndex]);
        }
    }

    s16 modelIndex = entity->m_nModelIndex;
    CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[modelIndex];
    CColModel* colModel = modelInfo->GetColModel();
    if (modelIndex == 0x106 || modelIndex == 0x107 || modelIndex == 0x117) {
        colModel = CModelInfo::ms_modelInfoPtrs[0x105]->GetColModel();
    }
    self->m_dimMin = colModel->m_boundBox.m_vecMin;
    self->m_dimMax = colModel->m_boundBox.m_vecMax;
    if (vehicleModelInfo != NULL) {
        tHandlingData* handlingData = static_cast<tHandlingData*>(vehicleModelInfo->m_pHandlingData);
        if ((handlingData->m_nModelFlags & 0x8000000) != 0) {
            tBoatHandlingData* boatHandling = static_cast<tBoatHandlingData*>(vehicleModelInfo->m_pHandling168);
            self->m_dimMin.x *= boatHandling->m_vecMinDimAdjust.x;
            self->m_dimMax.x *= boatHandling->m_vecMaxDimAdjust.x;
            self->m_dimMin.y *= boatHandling->m_vecMinDimAdjust.y;
            self->m_dimMax.y *= boatHandling->m_vecMaxDimAdjust.y;
            self->m_dimMin.z += boatHandling->m_vecMinDimAdjust.z;
            self->m_dimMax.z += boatHandling->m_vecMaxDimAdjust.z;
        }
    }

    f32 stepX = (self->m_dimMax.x - self->m_dimMin.x) * 0.5f;
    f32 stepY = (self->m_dimMax.y - self->m_dimMin.y) * 0.5f;
    f32 stepZ = (self->m_dimMax.z - self->m_dimMin.z) * 0.5f;
    self->m_step.x = stepX;
    self->m_step.y = stepY;
    self->m_step.z = stepZ;
    if (stepX < stepZ && stepY < stepZ) {
        self->m_stepRatio.z = 1.0f;
        self->m_stepRatio.y = stepY / stepZ;
        self->m_stepRatio.x = stepX / stepZ;
    } else if (self->m_step.x < self->m_step.y && self->m_step.z < self->m_step.y) {
        self->m_stepRatio.y = 1.0f;
        self->m_stepRatio.z = self->m_step.z / self->m_step.y;
        self->m_stepRatio.x = self->m_step.x / self->m_step.y;
    } else {
        self->m_stepRatio.x = 1.0f;
        self->m_stepRatio.y = self->m_step.y / self->m_step.x;
        self->m_stepRatio.z = self->m_step.z / self->m_step.x;
    }

    self->m_fVolumeUnderWater = 0.0f;
    self->m_numSteps = 1.0f;
    self->m_haveVolume = 0;
    self->m_impulsePoint.x = 0.0f;
    self->m_impulsePoint.y = 0.0f;
    self->m_impulsePoint.z = 0.0f;
    self->m_position = entity->GetPosition();
    self->m_buoyancy = buoyancy;
    self->m_positionZ.x = 0.0f;
    self->m_positionZ.z = self->m_position.z;
    self->m_positionZ.y = 0.0f;
}

extern "C" s32 cBuoyancy_CalcBuoyancyForce(cBuoyancy* self, CPhysical* entity, CVectorPad* outPoint, CVector* outImpulse) {
    if (self->m_haveVolume == 0) {
        return 0;
    }

    CVectorPad pt = self->m_impulsePoint;
    outPoint->x = self->m_matrix.right.x * pt.x + self->m_matrix.up.x * pt.y + self->m_matrix.at.x * pt.z;
    outPoint->y = self->m_matrix.right.y * pt.x + self->m_matrix.up.y * pt.y + self->m_matrix.at.y * pt.z;
    outPoint->z = self->m_matrix.right.z * pt.x + self->m_matrix.up.z * pt.y + self->m_matrix.at.z * pt.z;
    outImpulse->x = 0.0f;
    outImpulse->y = 0.0f;
    f32 zForce = self->m_fVolumeUnderWater * self->m_buoyancy * CTimer::ms_fTimeStep;
    outImpulse->z = zForce;
    f32 weight = entity->m_vecFrictionMoveSpeed.z * entity->m_fMass;
    if (zForce * 4.0f < weight) {
        f32 diff = zForce - weight;
        outImpulse->z = (diff > outImpulse->x) ? diff : outImpulse->x;
    }
    return 1;
}

extern "C" void cBuoyancy_FindWaterLevel(cBuoyancy* self, CVectorPad* posZ, CVectorPad* waterLevel, s32* waterPos) {
    *waterPos = 1;
    CVectorPad xWaterLevel = Multiply3x3(self->m_matrix, *waterLevel);
    f32 worldX = xWaterLevel.x + self->m_position.x;
    f32 worldY = xWaterLevel.y + self->m_position.y;
    FUN_0026ee50(worldX, worldY, self->m_position.z, &waterLevel->z, 1);
    f32 localZ = waterLevel->z - (xWaterLevel.z + posZ->z);
    waterLevel->z = localZ;
    if (localZ > self->m_dimMax.z) {
        waterLevel->z = self->m_dimMax.z;
        *waterPos = 2;
    } else if (localZ < self->m_dimMin.z) {
        waterLevel->z = self->m_dimMin.z;
        *waterPos = 0;
    }
}

extern "C" void cBuoyancy_FindWaterLevelNorm(cBuoyancy* self, CVectorPad* posZ, CVectorPad* waterLevel, s32* waterPos, CVectorPad* outNormal) {
    *waterPos = 1;
    CVectorPad xWaterLevel = Multiply3x3(self->m_matrix, *waterLevel);
    CVectorPad normal = xWaterLevel;
    f32 worldX = normal.x + self->m_position.x;
    f32 worldY = normal.y + self->m_position.y;
    FUN_0026ee50(worldX, worldY, self->m_position.z, &waterLevel->z, 1);
    waterLevel->z -= normal.z + posZ->z;
    if (waterLevel->z >= self->m_dimMin.z) {
        GetWaterNormal(worldX, worldY, &normal);
        *outNormal = normal;
    }
    if (waterLevel->z > self->m_dimMax.z) {
        waterLevel->z = self->m_dimMax.z;
        *waterPos = 2;
    } else if (waterLevel->z < self->m_dimMin.z) {
        waterLevel->z = self->m_dimMin.z;
        GetWaterNormal(worldX, worldY, &normal);
        *outNormal = normal;
        *waterPos = 0;
    }
}

extern "C" void cBuoyancy_SimpleCalcBuoyancy(cBuoyancy* self) {
    for (f32 x = self->m_dimMin.x; x <= self->m_dimMax.x; x += self->m_step.x) {
        for (f32 y = self->m_dimMin.y; y <= self->m_dimMax.y; y += self->m_step.y) {
            CVectorPad waterLevel;
            s32 waterPos;
            waterLevel.x = x;
            waterLevel.y = y;
            waterLevel.z = 0.0f;
            cBuoyancy_FindWaterLevel(self, &self->m_positionZ, &waterLevel, &waterPos);
            D_00488C64 = 1.0f;
            if (waterPos != 0) {
                CVectorPad waterLevelCopy = waterLevel;
                FUN_00369ee8(self, &waterLevelCopy);
            }
        }
    }
    self->m_fVolumeUnderWater /= ((self->m_dimMax.z - self->m_dimMin.z) * 9.0f);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_00369450);

INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_00369630);

INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_00369950);

INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_00369a80);

INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_00369bd8);

INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_00369db0);

INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_00369ee8);
#endif

#ifdef NON_MATCHING
extern "C" s32 cBuoyancy_ProcessBuoyancyBoat(f32 buoyancy, cBuoyancy* self, CBoat* boat, CVectorPad* outPoint, CVector* outImpulse, s32 noTurnForce) {
    s16 modelIndex = boat->m_nModelIndex;
    CVehicleModelInfo* vehicleModelInfo = NULL;
    if (modelIndex < CModelInfo::ms_numModelInfos) {
        vehicleModelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[modelIndex]);
    }

    if (boat != NULL) {
        f32 sinkOffset = boat->m_fSinkOffset;
        if (sinkOffset != 0.0f) {
            boat->SetPosn(boat->m_matrix.pos.x, boat->m_matrix.pos.y, boat->m_matrix.pos.z + sinkOffset);
            boat->m_fSinkOffset = 0.0f;
        }
    }

    const CVectorPad& pos = boat->GetPosition();
    f32 posX = pos.x;
    f32 posY = pos.y;
    f32 posZ = pos.z;
    if (!CWaterLevel_GetWaterLevel(posX, posY, posZ, &self->m_waterlevel, boat->m_bTouchingWater ? 1 : 0)) {
        return 0;
    }

    self->m_matrix = boat->GetMatrix();
    if (self->m_pAttachMatrix != NULL) {
        CMatrix* attach = static_cast<CMatrix*>(self->m_pAttachMatrix);
        attach->right.x = self->m_matrix.right.x;
        attach->right.y = self->m_matrix.right.y;
        attach->right.z = self->m_matrix.right.z;
        attach->up.x = self->m_matrix.up.x;
        attach->up.y = self->m_matrix.up.y;
        attach->up.z = self->m_matrix.up.z;
        attach->at.x = self->m_matrix.at.x;
        attach->at.y = self->m_matrix.at.y;
        attach->at.z = self->m_matrix.at.z;
        attach->pos.x = self->m_matrix.pos.x;
        attach->pos.y = self->m_matrix.pos.y;
        attach->pos.z = self->m_matrix.pos.z;
    }

    cBuoyancy_PreCalcSetup(buoyancy, self, boat);

    f32 invZ = 1.0f / ((self->m_dimMax.z - self->m_dimMin.z) * 9.0f);
    CVectorPad lastSampled;
    CVectorPad lastPos;
    f32 x = self->m_dimMin.x;
    for (s16 ix = 0; (f32)ix <= 2.0f; ix++) {
        f32 y = self->m_dimMin.y;
        for (s16 iy = 0; (f32)iy <= 2.0f; iy++) {
            CVectorPad waterLevel;
            CVectorPad normal;
            s32 waterPosition;
            waterLevel.x = x;
            waterLevel.y = y;
            waterLevel.z = 0.0f;
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 1.0f;
            cBuoyancy_FindWaterLevelNorm(self, &self->m_positionZ, &waterLevel, &waterPosition, &normal);

            CVectorPad upVec;
            upVec.x = 0.0f;
            upVec.y = 0.0f;
            upVec.z = 1.0f;
            f32 scale = D_00488C68;
            f32 invScale = 1.0f / (scale + 1.0f);
            CVectorPad blended;
            blended.x = upVec.x * scale + normal.x;
            blended.y = upVec.y * scale + normal.y;
            blended.z = upVec.z * scale + normal.z;
            normal.x = invScale * blended.x;
            normal.y = invScale * blended.y;
            normal.z = invScale * blended.z;
            lastSampled = normal;

            tBoatHandlingData* boatHandling = static_cast<tBoatHandlingData*>(vehicleModelInfo->m_pHandling168);
            D_00488C64 = boatHandling->m_aVolumeDistribution[ix + iy * 3];
            if (waterPosition != 0) {
                CVectorPad waterLevelCopy = waterLevel;
                f32 volume = cBuoyancy_SimpleSumBuoyancyData(self, &waterLevelCopy);

                CVectorPad relPos;
                relPos.x = boat->m_matrix.right.x * x + boat->m_matrix.up.x * y;
                relPos.y = boat->m_matrix.right.y * x + boat->m_matrix.up.y * y;
                relPos.z = boat->m_matrix.right.z * x + boat->m_matrix.up.z * y;

                CVectorPad pointSpeed = boat->GetSpeed(relPos);
                f32 dot = DotProduct(pointSpeed, normal);
                tHandlingData* handlingData = static_cast<tHandlingData*>(boat->m_pHandlingData);
                f32 damping = 1.0f - handlingData->m_fSuspensionDampingLevel * dot;
                if (damping < 0.0f) {
                    damping = 0.0f;
                }

                f32 impulseMag = invZ * volume * self->m_buoyancy * CTimer::ms_fTimeStep * damping;
                CVector impulse;
                impulse.x = impulseMag * normal.x;
                impulse.y = impulseMag * normal.y;
                impulse.z = impulseMag * normal.z;
                outImpulse->x += impulse.x;
                outImpulse->y += impulse.y;
                outImpulse->z += impulse.z;
                lastSampled.x = impulse.x;
                lastSampled.y = impulse.y;
                lastSampled.z = impulse.z;

                if (noTurnForce == 0) {
                    waterLevel.z = self->m_dimMax.z;
                    CVectorPad worldPoint;
                    worldPoint.x = self->m_matrix.right.x * waterLevel.x + self->m_matrix.up.x * waterLevel.y + self->m_matrix.at.x * waterLevel.z;
                    worldPoint.y = self->m_matrix.right.y * waterLevel.x + self->m_matrix.up.y * waterLevel.y + self->m_matrix.at.y * waterLevel.z;
                    worldPoint.z = self->m_matrix.right.z * waterLevel.x + self->m_matrix.up.z * waterLevel.y + self->m_matrix.at.z * waterLevel.z;
                    lastPos = worldPoint;
                    CPhysical_ApplyTurnForce(impulse.x, impulse.y, impulse.z, worldPoint.x, worldPoint.y, worldPoint.z, boat);
                }
            }
            y += self->m_step.y;
        }
        x += self->m_step.x;
    }

    FindPlayerCoors(&lastSampled);
    f32 extraZ = 0.0f;
    f32 dx = lastSampled.x - posX;
    f32 dy = lastSampled.y - posY;
    f32 dz = lastSampled.z - posZ;
    if (dx * dx + dy * dy + dz * dz > 5000.0f) {
        FindPlayerCoors(&lastPos);
        f32 dx2 = lastPos.x - posX;
        f32 dy2 = lastPos.y - posY;
        f32 dz2 = lastPos.z - posZ;
        extraZ = (dx2 * dx2 + dy2 * dy2 + dz2 * dz2) - 5000.0f;
    }

    if (boat != NULL) {
        if (!boat->m_bFlag21) {
            f32 sink = 0.0f;
            if (extraZ > 0.0f) {
                f32 t = extraZ * 0.0002f;
                if (t > 0.75f) {
                    t = 0.75f;
                }
                sink = (boat->m_matrix.pos.z - 6.0f) * (t + 0.25f);
            }
            boat->m_fSinkOffset = sink;
            boat->SetPosn(boat->m_matrix.pos.x, boat->m_matrix.pos.y, boat->m_matrix.pos.z - sink);
        }
    }

    self->m_fVolumeUnderWater *= invZ;
    outPoint->x = self->m_matrix.right.x * self->m_impulsePoint.x + self->m_matrix.up.x * self->m_impulsePoint.y + self->m_matrix.at.x * self->m_impulsePoint.z;
    outPoint->y = self->m_matrix.right.y * self->m_impulsePoint.x + self->m_matrix.up.y * self->m_impulsePoint.y + self->m_matrix.at.y * self->m_impulsePoint.z;
    outPoint->z = self->m_matrix.right.z * self->m_impulsePoint.x + self->m_matrix.up.z * self->m_impulsePoint.y + self->m_matrix.at.z * self->m_impulsePoint.z;
    if (self->m_isBoat != 0) {
        return 1;
    }
    return self->m_haveVolume;
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_0036a090);
#endif

#ifdef NON_MATCHING
extern "C" void cBuoyancy_StaticInit(s32 init, s32 prio) __asm__("FUN_0036a9d8");
extern "C" void cBuoyancy_StaticInit(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        mod_Buoyancy.m_pAttachMatrix = NULL;
        mod_Buoyancy.m_bOwnsAttachedMatrix = 0;
    }
}
#else
extern "C" void FUN_0036a9d8(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        struct CMatrixAttach {
            CMatrix m;
            void* pAttach;
            u32 pad44;
            u64 owns : 1;
            u32 pad4C;
        };
        u32 base = (u32)&mod_Buoyancy;
        CMatrixAttach* ma = (CMatrixAttach*)(base + 0x20);
        ma->pAttach = NULL;
        ma->owns = 0;
    }
}
#endif

#ifdef NON_MATCHING
extern "C" void cBuoyancy_InitStatic(void) __asm__("FUN_0036aa10");
extern "C" void cBuoyancy_InitStatic(void) {
    cBuoyancy_StaticInit(1, 0xFFFF);
}
#else
extern "C" void FUN_0036aa10(void) {
    FUN_0036a9d8(1, 0xFFFF);
}
#endif

__asm__(".balign 8\n");
static inline f32 abs_f(f32 v) {
    return (v < 0.0f) ? -v : v;
}

#ifdef NON_MATCHING
extern "C" void CColTrianglePlane_Set(CColTrianglePlane* plane, const s16* verts, const CColTriangle* tri) {
    const s16* p0 = reinterpret_cast<const s16*>(reinterpret_cast<const u8*>(verts) + tri->a);
    const s16* p1 = reinterpret_cast<const s16*>(reinterpret_cast<const u8*>(verts) + tri->b);
    const s16* p2 = reinterpret_cast<const s16*>(reinterpret_cast<const u8*>(verts) + tri->c);

    f32 x0 = (f32)p0[0] * 0.0078125f;
    f32 y0 = (f32)p0[1] * 0.0078125f;
    f32 z0 = (f32)p0[2] * 0.0078125f;
    f32 e1x = (f32)p1[0] * 0.0078125f - x0;
    f32 e1y = (f32)p1[1] * 0.0078125f - y0;
    f32 e1z = (f32)p1[2] * 0.0078125f - z0;
    f32 e2x = (f32)p2[0] * 0.0078125f - x0;
    f32 e2y = (f32)p2[1] * 0.0078125f - y0;
    f32 e2z = (f32)p2[2] * 0.0078125f - z0;

    bool isDegenerate = false;
    CVectorPad normal;
    if (e2x == 0.0f && e1x == 0.0f && ((e2y == 0.0f && e1y == 0.0f) || (e2z == 0.0f && e1z == 0.0f))) {
        isDegenerate = true;
        normal.x = 0.0f;
        normal.y = -1.0f;
        normal.z = 0.0f;
    } else {
        normal.x = e2y * e1z - e2z * e1y;
        normal.y = -e2x * e1z + e2z * e1x;
        normal.z = e2x * e1y - e2y * e1x;
        normal.Normalise();
    }

    plane->normalX = (s16)(s32)(normal.x * 4096.0f + 0.5f);
    plane->normalY = (s16)(s32)(normal.y * 4096.0f + 0.5f);
    plane->normalZ = (s16)(s32)(normal.z * 4096.0f + 0.5f);
    f32 d = -1000.0f;
    if (!isDegenerate) {
        d = normal.x * x0 + normal.y * y0 + normal.z * z0;
    }
    plane->distLo = (s16)(s32)(d * 128.0f + 0.5f);

    u8 dir;
    if (abs_f(normal.x) > abs_f(normal.y) && abs_f(normal.x) > abs_f(normal.z)) {
        dir = (normal.x > 0.0f) ? 0 : 1;
    } else if (abs_f(normal.y) > abs_f(normal.z)) {
        dir = (normal.y > 0.0f) ? 2 : 3;
    } else {
        dir = (normal.z > 0.0f) ? 4 : 5;
    }
    plane->dir = dir;
}

extern "C" void CRubbish_Init(void) {
    COneSheet* sheets = reinterpret_cast<COneSheet*>(D_00746D00);
    COneSheet* endEmptyList = reinterpret_cast<COneSheet*>(D_00747600);
    COneSheet* startEmptyList = reinterpret_cast<COneSheet*>(D_00747648);
    COneSheet* startStaticsList = reinterpret_cast<COneSheet*>(D_00747690);
    COneSheet* endStaticsList = reinterpret_cast<COneSheet*>(D_007476D8);
    COneSheet* startMoversList = reinterpret_cast<COneSheet*>(D_00747720);
    COneSheet* endMoversList = reinterpret_cast<COneSheet*>(D_00747768);

    for (s16 i = 0; i < 32; i++) {
        COneSheet* sheet = &sheets[i];
        sheet->m_state = 0;
        sheet->m_next = (i < 31) ? &sheets[i + 1] : endEmptyList;
        sheet->m_prev = (i < 1) ? startEmptyList : &sheets[i - 1];
    }

    startEmptyList->m_next = &sheets[0];
    startEmptyList->m_prev = NULL;
    endEmptyList->m_next = NULL;
    endEmptyList->m_prev = &sheets[31];

    startStaticsList->m_next = endStaticsList;
    startStaticsList->m_prev = NULL;
    endStaticsList->m_next = NULL;
    endStaticsList->m_prev = startStaticsList;

    startMoversList->m_next = endMoversList;
    startMoversList->m_prev = NULL;
    endMoversList->m_next = NULL;
    endMoversList->m_prev = startMoversList;

    D_006F4020[0] = 0;
    D_006F4020[1] = 1;
    D_006F4020[2] = 2;
    D_006F4020[3] = 1;
    D_006F4020[4] = 3;
    D_006F4020[5] = 2;

    CTxdStore_PushCurrentTxd();
    void* txd = CTxdStore_FindTxdSlot(D_004B8D68);
    CTxdStore_SetCurrentTxd(txd);
    D_006F4010[0] = RwTextureRead(D_004B8D78, 0);
    D_006F4010[1] = RwTextureRead(D_004B8D88, 0);
    D_006F4010[2] = RwTextureRead(D_004B8D98, 0);
    D_006F4010[3] = RwTextureRead(D_004B8DA8, 0);
    CTxdStore_PopCurrentTxd();
    D_004CD5B0 = 0;
    D_004CD5B4 = 0xFF;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_0036aa30);

INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_0036ae10);
#endif

INCLUDE_ASM("asm/nonmatchings/waterlevel", func_0036AFC8);

#ifdef NON_MATCHING
void CRubbish::Update(void) {
    COneSheet* sheet = StartEmptyList.m_next;

    if (!bRubbishInvisible) {
        s32 nextVisibility = RubbishVisibility + 5;
        RubbishVisibility = (nextVisibility > 255) ? 255 : nextVisibility;
    } else {
        RubbishVisibility -= 5;
        if (RubbishVisibility < 0) {
            RubbishVisibility = 0;
        }
    }
    if (RubbishVisibility == 0) {
        return;
    }

    if (sheet != &EndEmptyList) {
        f32 spawnDist =
            (f32)(u8)CGeneral::GetRandomNumber() * 0.003921569f + 23.0f;
        s16 randomAngle = (s16)CGeneral::GetRandomNumber();
        f32 spawnAngle;
        if ((randomAngle & 1) == 0) {
            spawnAngle = TheCamera.Orientation +
                         (f32)(s32)((randomAngle & 0xFF) - 0x80) * 0.00625f;
        } else {
            spawnAngle =
                (f32)(u8)CGeneral::GetRandomNumber() * 0.02453125f;
        }

        const CVectorPad& camPos = TheCamera.GetPosition();
        sheet->m_basePos.x = camPos.x + spawnDist * GameSin(spawnAngle);
        sheet->m_basePos.y = camPos.y + spawnDist * GameCos(spawnAngle);
        s32 foundGround = 0;
        sheet->m_basePos.z =
            CWorld_FindGroundZFor3DCoord(sheet->m_basePos.x, sheet->m_basePos.y, camPos.z,
                         &foundGround) +
            0.1f;
        if (foundGround != 0) {
            CVectorPad pos;
            pos.x = sheet->m_basePos.x;
            pos.y = sheet->m_basePos.y;
            pos.z = sheet->m_basePos.z;
            sheet->m_state = 1;
            sheet->m_angle =
                (f32)(u8)CGeneral::GetRandomNumber() * 0.02453125f;
            sheet->m_isVisible =
                (CCullZones_FindAttributesForCoors(&pos, NULL) & 8) == 0 ? 1 : 0;
            sheet->RemoveFromList();
            sheet->AddToList(&StartStaticsList);
        }
    }

    COneSheet* node = StartMoversList.m_next;
    while (node != &EndMoversList) {
        COneSheet* next = node->m_next;
        u32 elapsed = CTimer::m_snTimeInMilliseconds - node->m_moveStart;
        u32 duration = node->m_moveDuration;
        if (elapsed < duration) {
            s16 step = (s16)((elapsed * 16) / duration);
            u32 stepTime = duration >> 4;
            f32 frac = (f32)(s32)(elapsed - step * stepTime) / (f32)(s32)stepTime;
            u8 type = node->m_animationType;
            f32 xyCurve =
                aRubbishAnimations[type][step] * (1.0f - frac) +
                aRubbishAnimations[type][step + 1] * frac;
            node->m_animatedPos.x = node->m_basePos.x + node->m_xDist * xyCurve;
            node->m_animatedPos.y = node->m_basePos.y + node->m_yDist * xyCurve;
            f32 t = (f32)elapsed / (f32)duration;
            f32 zCurve =
                aRubbishAnimations[type][step + 17] * (1.0f - frac) +
                aRubbishAnimations[type][step + 18] * frac;
            node->m_animatedPos.z = (1.0f - t) * node->m_basePos.z +
                                    t * node->m_targetZ +
                                    zCurve * node->m_animHeight;
            node->m_angle += CTimer::ms_fTimeStep * 0.04f;
            if (node->m_angle > 6.28f) {
                node->m_angle -= 6.28f;
            }
        } else {
            node->m_basePos.x += node->m_xDist;
            node->m_basePos.y += node->m_yDist;
            node->m_basePos.z = node->m_targetZ;
            node->m_state = 1;
            node->m_isVisible = node->m_targetIsVisible;
            node->RemoveFromList();
            node->AddToList(&StartStaticsList);
        }
        node = next;
    }

    u32 mask = 0x1F;
    if (Wind >= 0.1f) {
        mask = 7;
        if (Wind >= 0.4f) {
            mask = (Wind < 0.7f) ? 1 : 0;
        }
    }
    if ((CTimer::m_FrameCounter & mask) == 0) {
        u32 slot = CGeneral::GetRandomNumber() & 0x1F;
        COneSheet* target = &aRubbishSheets[slot];
        if (target->m_state == 1) {
            target->m_moveStart = CTimer::m_snTimeInMilliseconds;
            target->m_moveDuration =
                (u32)FloatToInt(Wind * 1500.0f + 1000.0f);
            target->m_animHeight = 0.2f;
            f32 dist = Wind * 3.0f;
            target->m_xDist = dist;
            target->m_yDist = dist;
            s32 foundGround = 0;
            target->m_targetZ =
                CWorld_FindGroundZFor3DCoord(target->m_basePos.x + dist,
                             target->m_basePos.y + dist,
                             target->m_basePos.z + 3.0f, &foundGround) +
                0.1f;
            CVectorPad pos;
            pos.x = target->m_basePos.x + target->m_xDist;
            pos.y = target->m_basePos.y + target->m_yDist;
            pos.z = target->m_targetZ;
            target->m_targetIsVisible =
                (CCullZones_FindAttributesForCoors(&pos, NULL) & 8) == 0 ? 1 : 0;
            if (foundGround != 0) {
                target->m_animationType = 1;
                target->m_state = 2;
                target->RemoveFromList();
                target->AddToList(&StartMoversList);
            }
        }
    }

    u32 start = (CTimer::m_FrameCounter & 0xF) * 2;
    for (s32 i = start; i < (s32)(start + 2); i++) {
        COneSheet* farSheet = &aRubbishSheets[i];
        if (farSheet->m_state == 1) {
            const CVectorPad& camPos = TheCamera.GetPosition();
            f32 dx = farSheet->m_basePos.x - camPos.x;
            f32 dy = farSheet->m_basePos.y - camPos.y;
            if (dx * dx + dy * dy > 576.0f) {
                farSheet->m_state = 0;
                farSheet->RemoveFromList();
                farSheet->AddToList(&StartEmptyList);
            }
        }
    }
}

void CRubbish::Render(void) {
    f32 r = (f32)(s32)(gTimeCycle->m_fCurrentAmbientRed * 255.0f);
    f32 g = (f32)(s32)(gTimeCycle->m_fCurrentAmbientGreen * 255.0f);
    f32 b = (f32)(s32)(gTimeCycle->m_fCurrentAmbientBlue * 255.0f);
    if (r > 255.0f) {
        r = 255.0f;
    }
    if (g > 255.0f) {
        g = 255.0f;
    }
    if (b > 255.0f) {
        b = 255.0f;
    }

    if (RubbishVisibility != 0 && gTimeCycle->m_fExtraColourInter <= 0.0f) {
        RwRenderStateSet(6, 0);
        RwRenderStateSet(10, 1);
        RwRenderStateSet(11, 1);

        u8 cr = (r >= 0.0f) ? (u8)(s32)r : 0;
        u8 cg = (g >= 0.0f) ? (u8)(s32)g : 0;
        u8 cb = (b >= 0.0f) ? (u8)(s32)b : 0;

        for (s16 pass = 0; pass < 4; pass++) {
            if (pass < 3) {
                RwRenderStateSet(1, (s32)(u32)gpRubbishTexture[pass]->raster);
            }
            TempBufferIndicesStored = 0;
            TempBufferVerticesStored = 0;

            for (s16 i = pass * 8; i < (pass + 1) * 8; i++) {
                COneSheet* sheet = &aRubbishSheets[i];
                u8 state = sheet->m_state;
                if (state == 0) {
                    continue;
                }

                u32 alpha = 100;
                f32 x;
                f32 y;
                f32 z;
                if (state == 1) {
                    x = sheet->m_basePos.x;
                    y = sheet->m_basePos.y;
                    z = sheet->m_basePos.z;
                    if (sheet->m_isVisible == 0) {
                        alpha = 0;
                    }
                } else {
                    x = sheet->m_animatedPos.x;
                    y = sheet->m_animatedPos.y;
                    z = sheet->m_animatedPos.z;
                    if (sheet->m_isVisible == 0 ||
                        sheet->m_targetIsVisible == 0) {
                        f32 t =
                            (f32)(CTimer::m_snTimeInMilliseconds -
                                  sheet->m_moveStart) /
                            (f32)sheet->m_moveDuration;
                        f32 visibility = 0.0f;
                        if (sheet->m_isVisible != 0) {
                            visibility = 1.0f - t;
                        }
                        if (sheet->m_targetIsVisible != 0) {
                            visibility += t;
                        }
                        alpha = FloatToInt(visibility * 100.0f);
                    }
                }

                const CVectorPad& camPos = TheCamera.GetPosition();
                f32 dx = x - camPos.x;
                f32 dy = y - camPos.y;
                f32 dist = CVectorSqrt(dx * dx + dy * dy);
                if (dist < 2.0f) {
                    z -= (2.0f - dist) * 0.0495f;
                }
                if (dist < 23.0f) {
                    if (dist >= 20.0f) {
                        f32 fa = (f32)alpha;
                        alpha = FloatToInt(
                            fa - fa * (dist - 20.0f) * 0.33333334f);
                    }
                    u8 ca = (u8)(((u32)alpha * (u32)RubbishVisibility) >> 8);

                    f32 rot = sheet->m_angle;
                    f32 ux;
                    f32 uy;
                    f32 vx;
                    f32 vy;
                    if (pass == 0) {
                        ux = GameSin(rot) * 0.4f;
                        uy = GameCos(rot) * 0.4f;
                        vx = GameCos(rot) * 0.4f;
                        vy = GameSin(rot) * -0.4f;
                    } else if (pass == 1) {
                        ux = GameSin(rot) * 0.8f;
                        uy = GameCos(rot) * 0.8f;
                        vx = GameCos(rot) * 0.8f;
                        vy = GameSin(rot) * -0.8f;
                    } else {
                        ux = GameSin(rot) * 0.3f;
                        uy = GameCos(rot) * 0.3f;
                        vx = GameCos(rot) * 0.3f;
                        vy = GameSin(rot) * -0.3f;
                    }

                    RwIm3DVertexStub* v =
                        &TempBufferRenderVertices[TempBufferVerticesStored];
                    v[0].x = x + ux + vx;
                    v[0].y = y + uy + vy;
                    v[0].z = z;
                    v[1].x = x + ux - vx;
                    v[1].y = y + uy - vy;
                    v[1].z = z;
                    v[2].x = x - ux + vx;
                    v[2].y = y - uy + vy;
                    v[2].z = z;
                    v[3].x = x - ux - vx;
                    v[3].y = y - uy - vy;
                    v[3].z = z;
                    for (s32 k = 0; k < 4; k++) {
                        v[k].r = cr;
                        v[k].g = cg;
                        v[k].b = cb;
                        v[k].a = ca;
                    }
                    if (pass < 2) {
                        v[0].u = 0.0f;
                        v[0].v = 0.0f;
                        v[1].u = 1.0f;
                        v[1].v = 0.0f;
                        v[2].u = 0.0f;
                        v[2].v = 1.0f;
                        v[3].u = 1.0f;
                        v[3].v = 1.0f;
                    } else {
                        v[0].u = 1.0f;
                        v[0].v = 0.0f;
                        v[1].u = 0.0f;
                        v[1].v = 0.0f;
                        v[2].u = 1.0f;
                        v[2].v = 1.0f;
                        v[3].u = 0.0f;
                        v[3].v = 1.0f;
                    }

                    s16 baseVertex = (s16)TempBufferVerticesStored;
                    for (s16 k = 0; k < 6; k++) {
                        TempBufferRenderIndexList[TempBufferIndicesStored + k] =
                            RubbishIndexList[k] + baseVertex;
                    }
                    TempBufferVerticesStored += 4;
                    TempBufferIndicesStored += 6;
                }
            }

            if (TempBufferIndicesStored != 0 &&
                RwIm3DTransform(TempBufferRenderVertices,
                             TempBufferVerticesStored, NULL, 1)) {
                RwIm3DRenderIndexedPrimitive(3, TempBufferRenderIndexList,
                             TempBufferIndicesStored);
                RwIm3DEnd();
            }
        }

        RwRenderStateSet(11, 0);
        RwRenderStateSet(6, 0);
        RwRenderStateSet(10, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_0036afd0);

INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_0036b7e0);
#endif

#ifdef NON_MATCHING
void COneSheet::AddToList(COneSheet* list) {
    m_prev = list;
    m_next = list->m_next;
    list->m_next = this;
    m_next->m_prev = this;
}

void COneSheet::RemoveFromList(void) {
    m_next->m_prev = m_prev;
    m_prev->m_next = m_next;
}
#else
extern "C" void FUN_0036c0c0(u8* node, u8* head) {
    void* next = *(void**)(head + 0x40);
    *(void**)(node + 0x44) = head;
    *(void**)(node + 0x40) = next;
    *(void**)(head + 0x40) = node;
    *(void**)(*(u8**)(node + 0x40) + 0x44) = node;
}

extern "C" void FUN_0036c0e0(u8* node) {
    *(void**)(*(u8**)(node + 0x40) + 0x44) = *(void**)(node + 0x44);
    *(void**)(*(u8**)(node + 0x44) + 0x40) = *(void**)(node + 0x40);
}
#endif

#ifdef NON_MATCHING
void CRubbish::StirUp(CVehicle* veh) {
    if (((veh->m_nRandomSeed ^ CTimer::m_FrameCounter) & 3) != 0) {
        return;
    }

    const CVectorPad& pos = veh->GetPosition();
    const CVectorPad& camPos = TheCamera.GetPosition();
    if (abs_f(pos.x - camPos.x) >= 20.0f ||
        abs_f(pos.y - camPos.y) >= 20.0f) {
        return;
    }

    f32 sx = veh->m_vecFrictionMoveSpeed.x;
    f32 sy = veh->m_vecFrictionMoveSpeed.y;
    if (abs_f(sx) <= 0.05f && abs_f(sy) <= 0.05f) {
        return;
    }

    f32 speed = CVectorSqrt(sx * sx + sy * sy);
    if (speed <= 0.05f) {
        return;
    }

    f32 upX = veh->m_matrix.up.x;
    f32 upY = veh->m_matrix.up.y;
    CColModel* colModel =
        CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex]->GetColModel();
    f32 maxX = colModel->m_boundBox.m_vecMax.x;
    f32 maxY = colModel->m_boundBox.m_vecMax.y;
    bool movingForward = (sx * upX + sy * upY) > 0.0f;

    for (COneSheet* sheet = StartStaticsList.m_next;
         sheet != &EndStaticsList; sheet = sheet->m_next) {
        f32 cx = sheet->m_basePos.x;
        f32 cy = sheet->m_basePos.y;
        f32 projFwd = (cx - pos.x) * upX + (cy - pos.y) * upY;
        bool inRange;
        if (movingForward) {
            inRange = (projFwd < maxY * -0.5f && projFwd > maxY * -1.5f);
        } else {
            inRange = (projFwd > maxY * 0.5f && projFwd < maxY * 1.5f);
        }
        if (!inRange) {
            continue;
        }

        f32 projSide =
            abs_f((cx - pos.x) * veh->m_matrix.right.x +
                  (cy - pos.y) * veh->m_matrix.right.y);
        if (projSide >= maxX * 1.5f) {
            continue;
        }

        f32 jumpSpeed = (projSide >= maxX) ? (speed * 0.5f) : speed;
        if (jumpSpeed <= 0.05f) {
            continue;
        }

        sheet->m_state = 2;
        sheet->m_animationType = (jumpSpeed <= 0.15f) ? 1 : 2;
        sheet->m_moveDuration = 2000;
        sheet->m_animHeight = speed * 3.0f;

        f32 vx = veh->m_vecFrictionMoveSpeed.x;
        f32 vy = veh->m_vecFrictionMoveSpeed.y;
        f32 scale = (speed * 25.0f) / CVectorSqrt(vx * vx + vy * vy);
        f32 dx = vx * scale;
        f32 dy = vy * scale;
        sheet->m_xDist = dx;
        sheet->m_yDist = dy;
        sheet->m_moveStart = CTimer::m_snTimeInMilliseconds;
        sheet->m_targetZ =
            CWorld_FindGroundZFor3DCoord(cx + dx, cy + dy, sheet->m_basePos.z + 3.0f, NULL) +
            0.1f;
        sheet->RemoveFromList();
        sheet->AddToList(&StartMoversList);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/waterlevel", FUN_0036c100);
#endif

#ifdef NON_MATCHING
void CRubbish::SetVisibility(s32 visible) {
    bRubbishInvisible = visible ^ 1;
}
#else
extern "C" void FUN_0036c4e8(s32 enable) {
    D_004CD5B0 = enable ^ 1;
}
#endif
