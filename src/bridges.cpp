#include "common.h"
#include "CEntity.h"
#include "CMatrix.h"
#include "CPool.h"
#include "CObject.h"
#include "CModelInfo.h"

struct CFerrisWheelModels {
    u8 m_pad00[0x132];
    u16 m_nHubModel;   // 0x132
    u16 m_nCabinModel; // 0x134
};

struct CWorldMovingObject {
    CMatrix m_matrix;     // 0x00..0x3F
    CMatrix* m_pMatrix;   // 0x40
    u8 m_pad44[0x0C];     // 0x44..0x4F
    s32 m_bEnabled;       // 0x50
    s32 m_bDirty;         // 0x54
};

struct CWorldLevel {
    u8 m_pad000[0x650];
    CWorldMovingObject m_movingObject0; // 0x650
    u8 m_pad6A8[0x720 - 0x6A8];
    CWorldMovingObject m_movingObject1; // 0x720
};

extern "C" {
    extern CEntity* D_00486020;
    extern f32 D_00486024;
    extern f32 D_00486028;
    extern f32 D_0048602C;
    extern u8 D_00486030;
    extern u8 D_00486031;
    extern u8 D_00486032;
    extern u8 D_00486033;
    extern f32 D_00486034;
    extern f32 D_00486038;
    extern f32 D_0048603C;
    extern f32 D_00486040;
    extern f32 D_00486044;

    extern f32 D_0072D1F8[12];
    extern f32 D_0072D228[12];
    extern CObject* D_0072D258[12];
#ifndef NON_MATCHING
    extern u8* D_0048A040;
#endif
    extern s32 D_004873F0;
    extern const char D_004A5128[];
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern CMatrix TheCamera __asm__("D_006F44D0");
    extern CWorldLevel* pWorldLevel __asm__("D_0048F4F8");

    void CStreaming_RequestModel(s32 mi, s32 flags, const char* name) __asm__("FUN_003cb900");
    s32 CStreaming_HasModelLoaded(s32 mi) __asm__("FUN_003cba78");
    void SetModelIsDeletable(s32 mi) __asm__("FUN_003cbeb8");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* ent) __asm__("FUN_00472688");
    void CWorld_Add(void* ent) __asm__("FUN_0018f8f8");
    void CWorld_Remove(void* ent, s32 arg) __asm__("FUN_0018fa50");
    void UpdateRwFrame(CEntity* ent) __asm__("FUN_003c3208");
    void RemoveAndAdd(void* ent) __asm__("FUN_00347740");
    void SetFrictionMoveSpeed(void* ent, CVector* speed) __asm__("FUN_003562c0");
    void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
    f32 fmodf(f32 x, f32 y) __asm__("FUN_0044a8e8");
    void* CObject_Alloc(u32 size) __asm__("FUN_00131380");
    CObject* CObject_Construct(void* mem, s32 modelIndex, s32 createRW) __asm__("FUN_00130f40");

    void FUN_001755e0(void);
#ifdef NON_MATCHING
    void FerrisWheel_Shutdown(void) __asm__("FUN_00175600");
    void FerrisWheel_Update(void) __asm__("FUN_00175620");
    void FerrisWheel_Init(void) __asm__("FUN_00176310");
    void FerrisWheel_CreateCabins(void) __asm__("FUN_001763e0");
    void FerrisWheel_RemoveCabins(void) __asm__("FUN_00176680");
    void FerrisWheel_Start(void) __asm__("FUN_00176770");
    void FerrisWheel_Stop(void) __asm__("FUN_00176798");
    bool FerrisWheel_IsStopped(void) __asm__("FUN_001767a8");
    CObject* FerrisWheel_GetCabin(s32 idx) __asm__("FUN_001767c0");
#else
    void FUN_00175600(void);
    void FerrisWheel_Update(void) __asm__("FUN_00175620");
    void FerrisWheel_Init(void) __asm__("FUN_00176310");
    void FerrisWheel_CreateCabins(void) __asm__("FUN_001763e0");
    void FUN_00176680(void);
    void FUN_00176770(void);
    void FUN_00176798(void);
    bool FUN_001767a8(void);
    CObject* FUN_001767c0(s32 idx);
#endif
}

static inline void SetMatrixRotate(CMatrix* mat, f32 rx, f32 ry, f32 rz) {
    f32 cx = GameCos(rx);
    f32 sx = GameSin(rx);
    f32 cy = GameCos(ry);
    f32 sy = GameSin(ry);
    f32 cz = GameCos(rz);
    f32 sz = GameSin(rz);
    mat->pos.x = 0.0f;
    mat->pos.y = 0.0f;
    mat->pos.z = 0.0f;
    mat->at.y = sx;
    mat->right.y = sz * cy + cz * sx * sy;
    mat->right.x = cz * cy - sz * sx * sy;
    mat->up.x = -sz * cx;
    mat->at.x = cz * sy + sz * sx * cy;
    mat->at.z = cx * cy;
    mat->right.z = -cx * sy;
    mat->up.z = cz * cx;
    mat->up.y = sz * sy - cz * sx * cy;
}

void FUN_001755e0(void) {
    FerrisWheel_Init();
}

#ifdef NON_MATCHING
void FerrisWheel_Shutdown(void) {
    FerrisWheel_RemoveCabins();
}
#else
void FUN_00175600(void) {
    FUN_00176680();
}
#endif

static inline void CopyMatrixToRW(const CMatrix& mat, CMatrix* rwMat) {
    if (rwMat != NULL) {
        rwMat->right.x = mat.right.x;
        rwMat->right.y = mat.right.y;
        rwMat->right.z = mat.right.z;
        rwMat->up.x = mat.up.x;
        rwMat->up.y = mat.up.y;
        rwMat->up.z = mat.up.z;
        rwMat->at.x = mat.at.x;
        rwMat->at.y = mat.at.y;
        rwMat->at.z = mat.at.z;
        rwMat->pos.x = mat.pos.x;
        rwMat->pos.y = mat.pos.y;
        rwMat->pos.z = mat.pos.z;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FerrisWheel_Update(void) {
    if (D_00486020 == NULL) {
        return;
    }

    f32 dx = TheCamera.pos.x - D_00486020->m_matrix.pos.x;
    f32 dy = TheCamera.pos.y - D_00486020->m_matrix.pos.y;
    f32 dz = TheCamera.pos.z - D_00486020->m_matrix.pos.z;
    f32 distSq = dx * dx + dy * dy + dz * dz;
    if (distSq > 90000.0f) {
        FerrisWheel_RemoveCabins();
    } else if (distSq < 75625.0f) {
        FerrisWheel_CreateCabins();
    }

    f32 swingImpulse = 0.0f;
    switch (D_00486030) {
    case 0:
        D_00486024 += ms_fTimeStep * 0.02f * 0.01f;
        swingImpulse = D_00486034;
        if (D_00486024 >= 0.05f) {
            D_00486030 = 1;
            D_00486024 = 0.05f;
        }
        break;
    case 1:
        D_00486024 = 0.05f;
        if (D_00486031 != 0) {
            f32 angle = D_00486028;
            while (angle > 6.2831855f) {
                angle -= 6.2831855f;
            }
            if (angle < 0.5235988f) {
                angle += 0.5235988f;
            }
            f32 rem = fmodf(angle, 0.5235988f);
            D_0048602C = 0.5235988f - rem;
            if (D_0048602C < 0.1308997f) {
                D_0048602C += 0.5235988f;
            }
            D_00486031 = 0;
            D_00486030 = 2;
        }
        break;
    case 2:
        if (D_0048602C < 0.1308997f) {
            D_00486024 = GameSin(D_0048602C * 7.639437f) * 0.05f;
            swingImpulse = D_00486038;
        }
        if (D_00486024 <= 0.003f) {
            D_00486024 = 0.0f;
            D_00486030 = 3;
            D_0048602C = 0.0f;
        }
        break;
    case 3:
        D_00486024 = 0.0f;
        break;
    }

    if (D_0048602C > 0.0f) {
        D_0048602C -= D_00486024 * ms_fTimeStep * 0.02f;
    }
    f32 dAngle = D_00486024 * ms_fTimeStep * 0.02f;
    D_00486028 += dAngle;
    if (D_00486028 > 6.2831855f) {
        D_00486028 -= 6.2831855f;
    }

    f32 c = GameCos(dAngle);
    f32 s = GameSin(dAngle);

    CObjectPlaceable rotation;
    rotation.m_pMatrix = NULL;
    rotation.m_bOwnsMatrix = 0;
    rotation.m_matrix.right.x = 1.0f;
    rotation.m_matrix.right.y = 0.0f;
    rotation.m_matrix.right.z = 0.0f;
    rotation.m_matrix.up.x = 0.0f;
    rotation.m_matrix.up.y = c;
    rotation.m_matrix.up.z = s;
    rotation.m_matrix.at.x = 0.0f;
    rotation.m_matrix.at.y = -s;
    rotation.m_matrix.at.z = c;
    rotation.m_matrix.pos.x = 0.0f;
    rotation.m_matrix.pos.y = 0.0f;
    rotation.m_matrix.pos.z = 0.0f;

    {
        CObjectPlaceable transformed;
        transformed.m_pMatrix = NULL;
        transformed.m_bOwnsMatrix = 0;
        CMatrix& wheelMat = D_00486020->m_matrix;
        CMatrix& newMat = transformed.m_matrix;
        newMat.right.x = wheelMat.right.x;
        newMat.right.y = wheelMat.right.y;
        newMat.right.z = wheelMat.right.z;
        newMat.up.x = wheelMat.up.x * rotation.m_matrix.up.y + wheelMat.at.x * rotation.m_matrix.up.z;
        newMat.up.y = wheelMat.up.y * rotation.m_matrix.up.y + wheelMat.at.y * rotation.m_matrix.up.z;
        newMat.up.z = wheelMat.up.z * rotation.m_matrix.up.y + wheelMat.at.z * rotation.m_matrix.up.z;
        newMat.at.x = wheelMat.up.x * rotation.m_matrix.at.y + wheelMat.at.x * rotation.m_matrix.at.z;
        newMat.at.y = wheelMat.up.y * rotation.m_matrix.at.y + wheelMat.at.y * rotation.m_matrix.at.z;
        newMat.at.z = wheelMat.up.z * rotation.m_matrix.at.y + wheelMat.at.z * rotation.m_matrix.at.z;
        newMat.pos.x = wheelMat.right.x * rotation.m_matrix.pos.x +
                       wheelMat.up.x * rotation.m_matrix.pos.y +
                       wheelMat.at.x * rotation.m_matrix.pos.z + wheelMat.pos.x;
        newMat.pos.y = wheelMat.right.y * rotation.m_matrix.pos.x +
                       wheelMat.up.y * rotation.m_matrix.pos.y +
                       wheelMat.at.y * rotation.m_matrix.pos.z + wheelMat.pos.y;
        newMat.pos.z = wheelMat.right.z * rotation.m_matrix.pos.x +
                       wheelMat.up.z * rotation.m_matrix.pos.y +
                       wheelMat.at.z * rotation.m_matrix.pos.z + wheelMat.pos.z;
        wheelMat = newMat;
        D_00486020->UpdateRW();
    }

    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    if (pWorldLevel->m_movingObject0.m_bEnabled != 0) {
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        CWorldMovingObject& obj = pWorldLevel->m_movingObject0;
        obj.m_bDirty = 1;
        obj.m_matrix = D_00486020->m_matrix;
        CopyMatrixToRW(obj.m_matrix, obj.m_pMatrix);
    }
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    if (pWorldLevel->m_movingObject1.m_bEnabled != 0) {
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        CWorldMovingObject& obj = pWorldLevel->m_movingObject1;
        obj.m_bDirty = 1;
        obj.m_matrix = D_00486020->m_matrix;
        CopyMatrixToRW(obj.m_matrix, obj.m_pMatrix);
    }

    f32 radius = D_0048603C;
    if (D_00486032 != 0) {
        f32 wx = D_00486020->m_matrix.pos.x;
        f32 wy = D_00486020->m_matrix.pos.y;
        f32 wz = D_00486020->m_matrix.pos.z;
        for (s32 i = 0; i < 12; i++) {
            CObject* cabin = D_0072D258[i];
            if (cabin != NULL) {
                f32 ang = D_0072D228[i];
                f32 accel = ((D_0072D1F8[i] + swingImpulse) - ang * D_00486040) * D_00486044;
                D_0072D1F8[i] = accel;
                D_0072D228[i] = ang + accel * ms_fTimeStep;

                f32 cabAng = D_00486028 + (f32)i * 0.5235988f;
                f32 cc = GameCos(cabAng);
                f32 cs = GameSin(cabAng);
                f32 tx = wx + 0.0f;
                f32 ty = wy + cc * 0.0f + cs * radius;
                f32 tz = wz - cs * 0.0f + cc * radius;

                f32 dt = ms_fTimeStep > 1.0f ? ms_fTimeStep : 1.0f;
                f32 invDt = 1.0f / dt;
                CVector moveSpeed;
                moveSpeed.x = (tx - cabin->m_matrix.pos.x) * invDt;
                moveSpeed.y = (ty - cabin->m_matrix.pos.y) * invDt;
                moveSpeed.z = (tz - cabin->m_matrix.pos.z) * invDt;
                SetFrictionMoveSpeed(cabin, &moveSpeed);
                cabin->SetPosn(tx, ty, tz);

                CVectorPad savedPos = cabin->m_matrix.pos;
                SetMatrixRotate(&cabin->m_matrix, D_0072D228[i], 0.0f, 3.1415927f);
                cabin->m_matrix.pos.x = savedPos.x;
                cabin->m_matrix.pos.y = savedPos.y;
                cabin->m_matrix.pos.z = savedPos.z;
                cabin->UpdateRW();
                cabin->UpdateRwFrame();
                RemoveAndAdd(cabin);
            }
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/bridges", FUN_00175620);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FerrisWheel_Init(void) {
    CPool* pool = CPools::GetBuildingPool();
    for (s32 i = 11; i >= 0; i--) {
        D_0072D258[i] = NULL;
    }
    D_00486020 = NULL;
    for (s32 i = pool->m_nSize - 1; i >= 0; i--) {
        CEntity* ent = pool->GetSlot<CEntity>(i);
        if (ent != NULL && (s32)ent->m_nModelIndex == (s32)((CFerrisWheelModels*)gpModelIndices)->m_nHubModel) {
            D_00486020 = ent;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/bridges", FUN_00176310);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FerrisWheel_CreateCabins(void) {
    if (D_00486032 == 0) {
        s32 cabinModel = ((CFerrisWheelModels*)gpModelIndices)->m_nCabinModel;
        if (D_00486033 == 0) {
            CStreaming_RequestModel(cabinModel, 1, D_004A5128);
            D_00486033 = 1;
        }
        if (CStreaming_HasModelLoaded(cabinModel) != 0) {
            for (s32 i = 0; i < 12; i++) {
                D_0072D1F8[i] = 0.0f;
                D_0072D228[i] = 0.0f;
                CObject* cabin = CObject_Construct(CObject_Alloc(0x1F0), cabinModel, 1);
                D_0072D258[i] = cabin;
                if (cabin != NULL) {
                    cabin->SetPosn(D_00486020->m_matrix.pos.x,
                                   D_00486020->m_matrix.pos.y,
                                   D_00486020->m_matrix.pos.z);
                    CVectorPad pos = cabin->m_matrix.pos;
                    SetMatrixRotate(&cabin->m_matrix, 0.0f, 0.0f, 3.1415927f);
                    cabin->m_matrix.pos.x = pos.x;
                    cabin->m_matrix.pos.y = pos.y;
                    cabin->m_matrix.pos.z = pos.z;
                    CWorld_Add(cabin);
                    cabin->ObjectCreatedBy = 5;
                }
            }
            SetModelIsDeletable(cabinModel);
            D_00486033 = 0;
            D_00486032 = 1;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/bridges", FUN_001763e0);
#endif

#ifdef NON_MATCHING
void FerrisWheel_RemoveCabins(void) {
    if (D_00486032 != 0) {
        if (D_00486033 != 0) {
            SetModelIsDeletable(((CFerrisWheelModels*)gpModelIndices)->m_nCabinModel);
            D_00486033 = 0;
        }
        for (s32 i = 0; i < 12; i++) {
            D_0072D228[i] = 0.0f;
            D_0072D1F8[i] = 0.0f;
            CWorld_Remove(D_0072D258[i], 1);
            CObject* cabin = D_0072D258[i];
            D_004873F0 = 1;
            if (cabin != NULL) {
                cabin->DestroyEntity(3);
            }
            D_0072D258[i] = NULL;
            D_004873F0 = 0;
        }
        D_00486032 = 0;
    }
}
#else
void FUN_00176680(void) {
    if (D_00486032 != 0) {
        if (D_00486033 != 0) {
            SetModelIsDeletable(*(u16*)(D_0048A040 + 0x134));
            D_00486033 = 0;
        }
        for (s32 i = 0; i < 12; i++) {
            D_0072D228[i] = 0.0f;
            D_0072D1F8[i] = 0.0f;
            CWorld_Remove(D_0072D258[i], 1);
            CObject* cabin = D_0072D258[i];
            D_004873F0 = 1;
            if (cabin != NULL) {
                ((void (**)(CObject*, s32))cabin->m_vtable)[4](cabin, 3);
            }
            D_0072D258[i] = NULL;
            D_004873F0 = 0;
        }
        D_00486032 = 0;
    }
}
#endif

#ifdef NON_MATCHING
void FerrisWheel_Start(void) {
    if (D_00486030 != 1) {
        D_00486030 = 0;
        D_00486031 = 0;
    }
}
#else
void FUN_00176770(void) {
    if (D_00486030 != 1) {
        D_00486030 = 0;
        D_00486031 = 0;
    }
}
#endif

#ifdef NON_MATCHING
void FerrisWheel_Stop(void) {
    D_00486031 = 1;
}
#else
void FUN_00176798(void) {
    D_00486031 = 1;
}
#endif

#ifdef NON_MATCHING
bool FerrisWheel_IsStopped(void) {
    return D_00486030 == 3;
}
#else
bool FUN_001767a8(void) {
    return D_00486030 == 3;
}
#endif

#ifdef NON_MATCHING
CObject* FerrisWheel_GetCabin(s32 idx) {
    return D_0072D258[idx];
}
#else
CObject* FUN_001767c0(s32 idx) {
    return D_0072D258[idx];
}
#endif
