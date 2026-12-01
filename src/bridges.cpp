#include "common.h"
#include "CEntity.h"
#include "CMatrix.h"
#include "CPool.h"
#include "CObject.h"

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

    extern CPool* D_00487A9C;
    extern u8* D_0048A040;
    extern s32 D_004873F0;
    extern const char D_004A5128[];
    extern f32 D_004CD110;
    extern u8 D_006F44D0[];
    extern u8* D_0048F4F8;

    void FUN_003cb900(s32 mi, s32 flags, const char* name);
    s32 FUN_003cba78(s32 mi);
    void FUN_003cbeb8(s32 mi);
    void FUN_00472688(f32 x, f32 y, f32 z, void* ent);
    void FUN_0018f8f8(void* ent);
    void FUN_0018fa50(void* ent, s32 arg);
    void FUN_003c3208(CEntity* ent);
    void FUN_00347740(void* ent);
    void FUN_003562c0(void* ent, CVector* speed);
    void FUN_00471458(void);
    f32 FUN_0044a8e8(f32 x, f32 y);
    void* FUN_00131380(u32 size);
    CObject* FUN_00130f40(void* mem, s32 modelIndex, s32 createRW);

    void FUN_001755e0(void);
    void FUN_00175600(void);
    void FUN_00175620(void);
    void FUN_00176310(void);
    void FUN_001763e0(void);
    void FUN_00176680(void);
    void FUN_00176770(void);
    void FUN_00176798(void);
    bool FUN_001767a8(void);
    CObject* FUN_001767c0(s32 idx);
}

static inline void SetMatrixRotate(CMatrix* mat, f32 rx, f32 ry, f32 rz) {
    f32 cx = FUN_0044a0e0(rx);
    f32 sx = FUN_0044a2d0(rx);
    f32 cy = FUN_0044a0e0(ry);
    f32 sy = FUN_0044a2d0(ry);
    f32 cz = FUN_0044a0e0(rz);
    f32 sz = FUN_0044a2d0(rz);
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
    FUN_00176310();
}

void FUN_00175600(void) {
    FUN_00176680();
}

static inline void CopyMatrixToRW(CMatrix* mat, u8* rwMat) {
    if (rwMat != NULL) {
        *(f32*)(rwMat + 0x00) = mat->right.x;
        *(f32*)(rwMat + 0x04) = mat->right.y;
        *(f32*)(rwMat + 0x08) = mat->right.z;
        *(f32*)(rwMat + 0x10) = mat->up.x;
        *(f32*)(rwMat + 0x14) = mat->up.y;
        *(f32*)(rwMat + 0x18) = mat->up.z;
        *(f32*)(rwMat + 0x20) = mat->at.x;
        *(f32*)(rwMat + 0x24) = mat->at.y;
        *(f32*)(rwMat + 0x28) = mat->at.z;
        *(f32*)(rwMat + 0x30) = mat->pos.x;
        *(f32*)(rwMat + 0x34) = mat->pos.y;
        *(f32*)(rwMat + 0x38) = mat->pos.z;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00175620(void) {
    if (D_00486020 == NULL) {
        return;
    }
    f32 dx = *(f32*)(D_006F44D0 + 0x30) - D_00486020->m_matrix.pos.x;
    f32 dy = *(f32*)(D_006F44D0 + 0x34) - D_00486020->m_matrix.pos.y;
    f32 dz = *(f32*)(D_006F44D0 + 0x38) - D_00486020->m_matrix.pos.z;
    f32 distSq = dx * dx + dy * dy + dz * dz;
    if (distSq > 90000.0f) {
        FUN_00176680();
    } else if (distSq < 75625.0f) {
        FUN_001763e0();
    }

    f32 swingImpulse = 0.0f;
    switch (D_00486030) {
    case 0:
        D_00486024 += D_004CD110 * 0.02f * 0.01f;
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
            f32 rem = FUN_0044a8e8(angle, 0.5235988f);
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
            D_00486024 = FUN_0044a2d0(D_0048602C * 7.639437f) * 0.05f;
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
        D_0048602C -= D_00486024 * D_004CD110 * 0.02f;
    }
    f32 dAngle = D_00486024 * D_004CD110 * 0.02f;
    D_00486028 += dAngle;
    if (D_00486028 > 6.2831855f) {
        D_00486028 -= 6.2831855f;
    }

    f32 c = FUN_0044a0e0(dAngle);
    f32 s = FUN_0044a2d0(dAngle);
    CMatrix* wheelMat = &D_00486020->m_matrix;
    CMatrix rotMat;
    rotMat.right.x = wheelMat->right.x;
    rotMat.right.y = wheelMat->right.y;
    rotMat.right.z = wheelMat->right.z;
    rotMat.up.x = wheelMat->up.x * c + wheelMat->at.x * s;
    rotMat.up.y = wheelMat->up.y * c + wheelMat->at.y * s;
    rotMat.up.z = wheelMat->up.z * c + wheelMat->at.z * s;
    rotMat.at.x = wheelMat->up.x * -s + wheelMat->at.x * c;
    rotMat.at.y = wheelMat->up.y * -s + wheelMat->at.y * c;
    rotMat.at.z = wheelMat->up.z * -s + wheelMat->at.z * c;
    rotMat.pos.x = wheelMat->right.x * 0.0f + wheelMat->up.x * 0.0f + wheelMat->at.x * 0.0f + wheelMat->pos.x;
    rotMat.pos.y = wheelMat->right.y * 0.0f + wheelMat->up.y * 0.0f + wheelMat->at.y * 0.0f + wheelMat->pos.y;
    rotMat.pos.z = wheelMat->right.z * 0.0f + wheelMat->up.z * 0.0f + wheelMat->at.z * 0.0f + wheelMat->pos.z;
    *wheelMat = rotMat;
    CopyMatrixToRW(wheelMat, *(u8**)((u8*)wheelMat + 0x40));

    if (D_0048F4F8 == NULL) {
        FUN_00471458();
    }
    if (*(s32*)(D_0048F4F8 + 0x6A0) != 0) {
        if (D_0048F4F8 == NULL) {
            FUN_00471458();
        }
        u8* ws = D_0048F4F8;
        *(s32*)(ws + 0x6A4) = 1;
        *(CMatrix*)(ws + 0x650) = D_00486020->m_matrix;
        CopyMatrixToRW((CMatrix*)(ws + 0x650), *(u8**)(ws + 0x690));
    }
    if (D_0048F4F8 == NULL) {
        FUN_00471458();
    }
    if (*(s32*)(D_0048F4F8 + 0x770) != 0) {
        if (D_0048F4F8 == NULL) {
            FUN_00471458();
        }
        u8* ws = D_0048F4F8;
        *(s32*)(ws + 0x774) = 1;
        *(CMatrix*)(ws + 0x720) = D_00486020->m_matrix;
        CopyMatrixToRW((CMatrix*)(ws + 0x720), *(u8**)(ws + 0x760));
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
                D_0072D228[i] = ang + accel * D_004CD110;

                f32 cabAng = D_00486028 + (f32)i * 0.5235988f;
                f32 cc = FUN_0044a0e0(cabAng);
                f32 cs = FUN_0044a2d0(cabAng);
                f32 tx = wx + 0.0f;
                f32 ty = wy + cc * 0.0f + cs * radius;
                f32 tz = wz - cs * 0.0f + cc * radius;

                f32 dt = D_004CD110 > 1.0f ? D_004CD110 : 1.0f;
                f32 invDt = 1.0f / dt;
                CVector moveSpeed;
                moveSpeed.x = (tx - cabin->m_matrix.pos.x) * invDt;
                moveSpeed.y = (ty - cabin->m_matrix.pos.y) * invDt;
                moveSpeed.z = (tz - cabin->m_matrix.pos.z) * invDt;
                FUN_003562c0(cabin, &moveSpeed);
                FUN_00472688(tx, ty, tz, cabin);

                CVectorPad savedPos = cabin->m_matrix.pos;
                SetMatrixRotate(&cabin->m_matrix, D_0072D228[i], 0.0f, 3.1415927f);
                cabin->m_matrix.pos.x = savedPos.x;
                cabin->m_matrix.pos.y = savedPos.y;
                cabin->m_matrix.pos.z = savedPos.z;
                CopyMatrixToRW(&cabin->m_matrix, *(u8**)((u8*)cabin + 0x40));
                FUN_003c3208(cabin);
                FUN_00347740(cabin);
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
void FUN_00176310(void) {
    CPool* pool = D_00487A9C;
    for (s32 i = 11; i >= 0; i--) {
        D_0072D258[i] = NULL;
    }
    D_00486020 = NULL;
    for (s32 i = pool->m_nSize - 1; i >= 0; i--) {
        CEntity* ent = NULL;
        if (i >= 0 && i < pool->m_nSize && (pool->m_byteMap[i] & 0x80) == 0) {
            ent = (CEntity*)((u8*)pool->m_pSlots + i * 0x60);
        }
        if (ent != NULL && (s32)ent->m_nModelIndex == (s32)*(u16*)(D_0048A040 + 0x132)) {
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
void FUN_001763e0(void) {
    if (D_00486032 == 0) {
        if (D_00486033 == 0) {
            FUN_003cb900(*(u16*)(D_0048A040 + 0x134), 1, D_004A5128);
            D_00486033 = 1;
        }
        if (FUN_003cba78(*(u16*)(D_0048A040 + 0x134)) != 0) {
            for (s32 i = 0; i < 12; i++) {
                D_0072D1F8[i] = 0.0f;
                D_0072D228[i] = 0.0f;
                CObject* cabin = FUN_00130f40(FUN_00131380(0x1F0), (s32)*(u16*)(D_0048A040 + 0x134), 1);
                D_0072D258[i] = cabin;
                if (cabin != NULL) {
                    FUN_00472688(D_00486020->m_matrix.pos.x, D_00486020->m_matrix.pos.y, D_00486020->m_matrix.pos.z, cabin);
                    CObject* c = D_0072D258[i];
                    CVectorPad pos = c->m_matrix.pos;
                    SetMatrixRotate(&c->m_matrix, 0.0f, 0.0f, 3.1415927f);
                    c->m_matrix.pos.x = pos.x;
                    c->m_matrix.pos.y = pos.y;
                    c->m_matrix.pos.z = pos.z;
                    FUN_0018f8f8(D_0072D258[i]);
                    *((u8*)D_0072D258[i] + 0x1DC) = 5;
                }
            }
            FUN_003cbeb8(*(u16*)(D_0048A040 + 0x134));
            D_00486033 = 0;
            D_00486032 = 1;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/bridges", FUN_001763e0);
#endif

void FUN_00176680(void) {
    if (D_00486032 != 0) {
        if (D_00486033 != 0) {
            FUN_003cbeb8(*(u16*)(D_0048A040 + 0x134));
            D_00486033 = 0;
        }
        for (s32 i = 0; i < 12; i++) {
            D_0072D228[i] = 0.0f;
            D_0072D1F8[i] = 0.0f;
            FUN_0018fa50(D_0072D258[i], 1);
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

void FUN_00176770(void) {
    if (D_00486030 != 1) {
        D_00486030 = 0;
        D_00486031 = 0;
    }
}

void FUN_00176798(void) {
    D_00486031 = 1;
}

bool FUN_001767a8(void) {
    return D_00486030 == 3;
}

CObject* FUN_001767c0(s32 idx) {
    return D_0072D258[idx];
}
