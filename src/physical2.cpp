#include "CPhysical.h"
#include "CRect.h"

extern "C" {
    extern f32 D_004CD110;
    extern f32 D_004887C8;
    extern f32 D_004887CC;
    extern CPhysical* D_004CD2D8;
    extern u8* D_0048A040;
    extern u8** D_00486518;
    extern s32 D_004CD10C;
    extern u8 D_004CD2D1;
    extern u8 D_004CD128;
    extern u32 D_004CD150;
    extern u8 D_004E4A64[];
    extern u8 D_006EE290;
    extern u8 D_006EDEC0[];
    extern s32 D_006F3B90;
    extern s32 D_006F3380;
    extern u16 D_00486468;
    extern u8 D_006F3390[];
    extern u8 D_006F2B80[];
    extern u8 D_004CD2D5;
    extern s32 FUN_0010d438(CPhysical* self);
    extern s32 FUN_003c51c0(CPhysical* self);
    extern CPhysical* FUN_0024a430(void);
    extern void* FUN_0038e9f8(void* objInfo, f32* angle, u8* outByte);
    extern s32 FUN_0020c310(CPhysical* self);
    extern u32 FUN_00408058(void);
    extern void FUN_001330d0(CPhysical* other, void* colPoint);
    extern void FUN_0012ec90(f32 impulse, CPhysical* other, CVectorPad* vel, void* colPoint, s32);
    extern void FUN_00228e88(s32, CVectorPad*, s32);
    extern void FUN_001e17f0(CVectorPad*, u32);
    extern void FUN_0012f248(f32 impulse, CPhysical* other);
    extern void FUN_00347c28(CPhysical* other);
    extern s32 FUN_003c4170(f32 radius, CEntity* other, CVector* center);
    extern void FUN_0036d480(CEntity* other, void* out);
    extern void FUN_002fa7e0(f32 imp, f32 maxVelSq, void* pos, CPhysical* self, CPhysical* other, u8, u8);
    extern f32 FUN_0036c4f8(void* colPoint);
    extern void FUN_0043b558(CPhysical* other);
    extern void FUN_00347d20(f32 jx, f32 jy, f32 jz, CPhysical* self);
    extern void FUN_00347e78(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz, CPhysical* self);
    extern void FUN_00348790(f32 jx, f32 jy, f32 jz, CPhysical* self);
    extern void FUN_00348808(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz, CPhysical* self);
    extern s32 FUN_0036c558(u8 surfaceType);
    extern void FUN_001e9040(s32, s32, void*, void*, s32, s32, s32, s32, s32);
    extern s32 FUN_003c3f58(CPhysical* self, CEntity* other);
    extern s32 FUN_002b8ed0(CPhysical* self, void* col1, CEntity* other, void* col2, void* colPoint, s32, s32);
    extern void FUN_0034a930(CEntity* self, CEntity* other);
    extern void FUN_0018fa50(CPhysical* self, s32);
    extern void FUN_00472688(f32 x, f32 y, f32 z, CPhysical* self);
    extern void FUN_003c3208(CPhysical* self);
    extern void FUN_0018f8f8(CPhysical* self);
    void FUN_003562c0(CPhysical* self, const CVectorPad* v);
    s32 FUN_0034ec18(f32 friction, CPhysical* self, CPhysical* other, f32* colPoint);
    s32 FUN_0034b128(CPhysical* self, CPhysical* other, f32* colPoint, f32* outImp1, f32* outImp2);
}

static inline f32 PhysSqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 PhysFabs(f32 x) {
    return (x < 0.0f) ? -x : x;
}

static inline u64 PhysEntFlags(CEntity* e) {
    return *(u64*)((u8*)e + 0x48);
}

static inline u64 PhysFlags64(CPhysical* p) {
    return *(u64*)((u8*)p + 0xE8);
}

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_0034ac70(CPhysical* self, f32* colPoint, f32* outImpulse) {
    if ((PhysEntFlags(self) >> 19) & 1) {
        f32 speedDot = self->m_vecFrictionMoveSpeed.x * colPoint[8] +
                       self->m_vecFrictionMoveSpeed.y * colPoint[9] +
                       self->m_vecFrictionMoveSpeed.z * colPoint[10];
        if (speedDot >= 0.0f) {
            return 0;
        }
        f32 impulse = -speedDot * self->m_fMass;
        *outImpulse = impulse;
        f32 invMass = 1.0f / self->m_fMass;
        CVectorPad newSpeed;
        newSpeed.x = self->m_vecFrictionMoveSpeed.x + invMass * impulse * colPoint[8];
        newSpeed.y = self->m_vecFrictionMoveSpeed.y + invMass * impulse * colPoint[9];
        newSpeed.z = self->m_vecFrictionMoveSpeed.z + invMass * impulse * colPoint[10];
        FUN_003562c0(self, &newSpeed);
        return 1;
    }

    f32 rx = colPoint[0] - self->m_matrix.pos.x;
    f32 ry = colPoint[1] - self->m_matrix.pos.y;
    f32 rz = colPoint[2] - self->m_matrix.pos.z;

    f32 nx = colPoint[8];
    f32 ny = colPoint[9];
    f32 nz = colPoint[10];

    f32 wx = self->m_vecTurnSpeed.x + self->m_vecTurnFriction.x;
    f32 wy = self->m_vecTurnSpeed.y + self->m_vecTurnFriction.y;
    f32 wz = self->m_vecTurnSpeed.z + self->m_vecTurnFriction.z;

    f32 vx = (wy * rz - wz * ry) + self->m_vecFrictionMoveSpeed.x + self->m_vecMoveFriction.x;
    f32 vy = (-wx * rz + wz * rx) + self->m_vecFrictionMoveSpeed.y + self->m_vecMoveFriction.y;
    f32 vz = (wx * ry - wy * rx) + self->m_vecFrictionMoveSpeed.z + self->m_vecMoveFriction.z;

    f32 relVel = vx * nx + vy * ny + vz * nz;
    if (relVel >= 0.0f) {
        return 0;
    }

    f32 comX = self->m_matrix.right.x * self->m_vecCentreOfMass.x +
               self->m_matrix.up.x * self->m_vecCentreOfMass.y +
               self->m_matrix.at.x * self->m_vecCentreOfMass.z;
    f32 comY = self->m_matrix.right.y * self->m_vecCentreOfMass.x +
               self->m_matrix.up.y * self->m_vecCentreOfMass.y +
               self->m_matrix.at.y * self->m_vecCentreOfMass.z;
    f32 comZ = self->m_matrix.right.z * self->m_vecCentreOfMass.x +
               self->m_matrix.up.z * self->m_vecCentreOfMass.y +
               self->m_matrix.at.z * self->m_vecCentreOfMass.z;

    f32 dx = rx - comX;
    f32 dy = ry - comY;
    f32 dz = rz - comZ;

    f32 cx = dy * nz - dz * ny;
    f32 cy = -dx * nz + dz * nx;
    f32 cz = dx * ny - dy * nx;

    f32 denom = 1.0f / self->m_fMass + (cx * cx + cy * cy + cz * cz) / self->m_fTurnMass;
    f32 impulse = -(self->m_fElasticity + 1.0f) * relVel * (1.0f / denom);
    *outImpulse = impulse;

    f32 jx = impulse * nx;
    f32 jy = impulse * ny;
    f32 jz = impulse * nz;

    if ((PhysEntFlags(self) & 0xE) == 4 && nz < 0.7f) {
        jz *= 0.3f;
    }

    if ((PhysFlags64(self) & 0x400000000ULL) != 0) {
        return 1;
    }

    FUN_00347d20(jx, jy, jz, self);
    if ((PhysEntFlags(self) & 0xE) == 4 && D_004CD2D1 != 0) {
        return 1;
    }
    FUN_00347e78(jx, jy, jz, rx, ry, rz, self);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034ac70);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_0034b128(CPhysical* self, CPhysical* other, f32* colPoint, f32* outImp1, f32* outImp2) {
    CPhysical* ped2 = ((PhysEntFlags(other) & 0xE) == 6) ? other : NULL;
    CPhysical* ped1 = ((PhysEntFlags(self) & 0xE) == 6) ? self : NULL;
    u32 samePed = 0;

    if (self == D_004CD2D8 || other == D_004CD2D8) {
        return 0;
    }

    f32 scale1;
    if (((PhysEntFlags(other) >> 19) & 1) == 0) {
        scale1 = ((PhysFlags64(self) & 0x100000000ULL) != 0) ? 2.0f : 1.0f;
    } else {
        scale1 = 10.0f;
        if (ped2 != NULL) {
            samePed = (*(CPhysical**)((u8*)ped2 + 0x514) == ped1) ? 1 : 0;
        }
    }

    f32 scale2;
    bool bSamePed2 = false;
    if (((PhysEntFlags(self) >> 19) & 1) == 0) {
        scale2 = ((PhysFlags64(other) & 0x100000000ULL) != 0) ? 2.0f : 1.0f;
    } else {
        if (ped1 != NULL && FUN_0020c310(ped1) != 0 && (PhysEntFlags(other) & 0xE) == 4 &&
            (((PhysEntFlags(other) >> 4) & 0x1F) == 4 || ((PhysEntFlags(other) >> 4) & 0x1F) == 5 || (PhysEntFlags(self) & 0x200000000ULL) != 0)) {
            f32 diff = other->m_fMass - 2000.0f;
            if (diff < 0.0f) diff = 0.0f;
            scale2 = 1.0f / (diff * 0.0002f + 1.0f);
        } else {
            scale2 = 10.0f;
        }
        if ((PhysEntFlags(self) & 0xE) == 6) {
            bSamePed2 = (*(CPhysical**)((u8*)self + 0x514) == other);
        }
    }

    bool bFlag = ((PhysFlags64(other) & 0xC00000000ULL) == 0x400000000ULL);
    if (bFlag) {
        bSamePed2 = false;
    }

    f32 com1x = self->m_matrix.right.x * self->m_vecCentreOfMass.x + self->m_matrix.up.x * self->m_vecCentreOfMass.y + self->m_matrix.at.x * self->m_vecCentreOfMass.z;
    f32 com1y = self->m_matrix.right.y * self->m_vecCentreOfMass.x + self->m_matrix.up.y * self->m_vecCentreOfMass.y + self->m_matrix.at.y * self->m_vecCentreOfMass.z;
    f32 com1z = self->m_matrix.right.z * self->m_vecCentreOfMass.x + self->m_matrix.up.z * self->m_vecCentreOfMass.y + self->m_matrix.at.z * self->m_vecCentreOfMass.z;
    f32 com2x = other->m_matrix.right.x * other->m_vecCentreOfMass.x + other->m_matrix.up.x * other->m_vecCentreOfMass.y + other->m_matrix.at.x * other->m_vecCentreOfMass.z;
    f32 com2y = other->m_matrix.right.y * other->m_vecCentreOfMass.x + other->m_matrix.up.y * other->m_vecCentreOfMass.y + other->m_matrix.at.y * other->m_vecCentreOfMass.z;
    f32 com2z = other->m_matrix.right.z * other->m_vecCentreOfMass.x + other->m_matrix.up.z * other->m_vecCentreOfMass.y + other->m_matrix.at.z * other->m_vecCentreOfMass.z;

    if (((PhysEntFlags(self) & 0xE) == 4 && (PhysEntFlags(other) & 0xE) == 8 && ((*(u64*)((u8*)other + 0x1E0) >> 25) & 1) != 0) ||
        ((PhysEntFlags(other) & 0xE) == 4 && (PhysEntFlags(self) & 0xE) == 8 && ((*(u64*)((u8*)self + 0x1E0) >> 25) & 1) != 0)) {
        colPoint[10] = 0.0f;
    }

    if ((PhysEntFlags(other) & 0x80000000800ULL) != 0 && !bFlag) {
        if (((PhysEntFlags(self) >> 19) & 1) == 0) {
            f32 r1x = colPoint[0] - self->m_matrix.pos.x;
            f32 r1y = colPoint[1] - self->m_matrix.pos.y;
            f32 r1z = colPoint[2] - self->m_matrix.pos.z;
            f32 w1x = self->m_vecTurnSpeed.x + self->m_vecTurnFriction.x;
            f32 w1y = self->m_vecTurnSpeed.y + self->m_vecTurnFriction.y;
            f32 w1z = self->m_vecTurnSpeed.z + self->m_vecTurnFriction.z;
            f32 v1x = (w1y * r1z - w1z * r1y) + self->m_vecFrictionMoveSpeed.x + self->m_vecMoveFriction.x;
            f32 v1y = (-w1x * r1z + w1z * r1x) + self->m_vecFrictionMoveSpeed.y + self->m_vecMoveFriction.y;
            f32 v1z = (w1x * r1y - w1y * r1x) + self->m_vecFrictionMoveSpeed.z + self->m_vecMoveFriction.z;
            f32 nx = colPoint[8], ny = colPoint[9], nz = colPoint[10];
            f32 relVel = v1x * nx + v1y * ny + v1z * nz;
            if (relVel < 0.0f) {
                if ((PhysEntFlags(other) & 0xE) != 8) {
                    if ((PhysFlags64(other) & 0x400000000ULL) == 0) {
                        *(u64*)((u8*)other + 0x48) &= ~0x800ULL;
                        *(s32*)(&D_004E4A64[(u32)D_004CD128 * 400]) += 2;
                        D_004CD150 = D_004CD150 + 0x1E + (FUN_00408058() & 0xFFFF) % 0x1E;
                        goto check_freeze;
                    }
                } else {
                    f32 dx = r1x - com1x, dy = r1y - com1y, dz = r1z - com1z;
                    f32 cx = dy * nz - dz * ny, cy = -dx * nz + dz * nx, cz = dx * ny - dy * nx;
                    f32 m1 = 1.0f / (1.0f / self->m_fMass + (cx * cx + cy * cy + cz * cz) / self->m_fTurnMass);
                    f32 imp = (((PhysEntFlags(self) >> 33) & 1) == 0) ? -(self->m_fElasticity + 1.0f) * relVel * m1 : relVel * -m1;
                    *outImp1 = imp;
                    *outImp2 = imp;
                    if (*((u8*)other + 0x1D9) != 0 && imp > 20.0f) {
                        FUN_001330d0(other, colPoint);
                        if ((PhysEntFlags(other) & 0x200) == 0) {
                            if ((PhysFlags64(self) & 0x400000000ULL) == 0) {
                                f32 jx = imp * (nx * 0.2f), jy = imp * (ny * 0.2f), jz = imp * (nz * 0.2f);
                                FUN_00347d20(jx, jy, jz, self);
                                FUN_00347e78(jx, jy, jz, r1x, r1y, r1z, self);
                            }
                            return 0;
                        }
                    }
                    f32 dmgThresh = *(f32*)((u8*)other + 0x1C8);
                    bool doSmash = false;
                    if (dmgThresh > 0.0f) {
                        if (*outImp1 > dmgThresh) {
                            doSmash = true;
                        }
                    } else if (((PhysEntFlags(self) >> 34) & 1) != 0) {
                        doSmash = true;
                    }
                    if (doSmash && (PhysFlags64(other) & 0x400000000ULL) == 0) {
                        u8* mi = ((s32)other->m_nModelIndex < D_004CD10C) ? *(u8**)(D_00486518[other->m_nModelIndex]) : NULL;
                        bool isSmashable = (mi != NULL && (mi[0x10] == 1 || mi[0x10] == 3) && ((*(u16*)(mi + 0x3A) & 0x6000) != 0));
                        if (isSmashable) {
                            FUN_0012ec90(*outImp1, other, &self->m_vecFrictionMoveSpeed, (CVectorPad*)colPoint, 0);
                        } else {
                            *(u64*)((u8*)other + 0x48) &= ~0x800ULL;
                        }
                        if ((s32)other->m_nModelIndex == (s32)*(u16*)(D_0048A040 + 0x4C) && ((*(u64*)((u8*)other + 0x1E0) >> 22) & 1) == 0) {
                            CVectorPad pos = *(CVectorPad*)&other->m_matrix.pos;
                            pos.z -= 0.5f;
                            FUN_00228e88(5, &pos, 1);
                            FUN_00228e88(6, &pos, 1);
                            *(u64*)((u8*)other + 0x1E0) |= 0x400000ULL;
                            goto check_freeze;
                        }
                        if (((s32)other->m_nModelIndex == (s32)*(u16*)(D_0048A040 + 0x2A) || (s32)other->m_nModelIndex == (s32)*(u16*)(D_0048A040 + 0x2C)) &&
                            ((*(u64*)((u8*)other + 0x1E0) >> 22) & 1) == 0) {
                            CVectorPad pos = *(CVectorPad*)&other->m_matrix.pos;
                            FUN_001e17f0(&pos, (FUN_00408058() & 0xFFFF) % 100);
                            *(u64*)((u8*)other + 0x1E0) |= 0x400000ULL;
                            goto check_freeze;
                        }
                        if ((PhysEntFlags(other) & 0xE) == 8) {
                            typedef s32 (*VFn)(CPhysical*);
                            if (((VFn)((void**)other->m_vtable)[0x14 / 4])(other) == 0) {
                                u16 mid = (u16)other->m_nModelIndex;
                                if (mid != *(u16*)(D_0048A040 + 0x8A) && mid != *(u16*)(D_0048A040 + 0xBE) && mid != *(u16*)(D_0048A040 + 0xC0)) {
                                    *(u64*)((u8*)other + 0x1E0) |= 0x400000ULL;
                                    goto check_freeze;
                                }
                            }
                        }
                        goto check_freeze;
                    }
                    u8* mi = ((s32)other->m_nModelIndex < D_004CD10C) ? *(u8**)(D_00486518[other->m_nModelIndex]) : NULL;
                    if (mi != NULL && (mi[0x10] == 1 || mi[0x10] == 3) && ((*(u16*)(mi + 0x3A) & 0x6000) != 0)) {
                        FUN_0012f248(*outImp1, other);
                    }
                    f32 j = *outImp1;
                    f32 jx = j * nx, jy = j * ny, jz = j * nz;
                    if ((PhysEntFlags(self) & 0xE) == 4 && nz < 0.7f) {
                        jz *= 0.3f;
                    }
                    if ((PhysFlags64(self) & 0x400000000ULL) != 0) {
                        return 1;
                    }
                    FUN_00347d20(jx, jy, jz, self);
                    if ((PhysEntFlags(self) & 0xE) == 4 && D_004CD2D1 != 0) {
                        return 1;
                    }
                    FUN_00347e78(jx, jy, jz, r1x, r1y, r1z, self);
                    return 1;
                }
            }
        } else {
            f32 nx = colPoint[8], ny = colPoint[9], nz = colPoint[10];
            f32 relVel = self->m_vecFrictionMoveSpeed.x * nx + self->m_vecFrictionMoveSpeed.y * ny + self->m_vecFrictionMoveSpeed.z * nz;
            if (relVel < 0.0f) {
                if ((PhysEntFlags(other) & 0xE) == 8) {
                    *outImp1 = -relVel * self->m_fMass;
                    *outImp2 = *outImp1;
                    f32 dmgThresh = *(f32*)((u8*)other + 0x1C8);
                    if (dmgThresh <= 0.0f || *outImp1 <= dmgThresh) {
                        u8* mi = ((s32)other->m_nModelIndex < D_004CD10C) ? *(u8**)(D_00486518[other->m_nModelIndex]) : NULL;
                        if (mi != NULL && (mi[0x10] == 1 || mi[0x10] == 3) && ((*(u16*)(mi + 0x3A) & 0x6000) != 0)) {
                            FUN_0012f248(*outImp1, other);
                        }
                        if ((PhysFlags64(self) & 0x400000000ULL) == 0) {
                            f32 invMass = 1.0f / self->m_fMass;
                            f32 k = self->m_fElasticity + 1.0f;
                            CVectorPad newVel;
                            newVel.x = self->m_vecFrictionMoveSpeed.x + invMass * (*outImp1) * (k * nx);
                            newVel.y = self->m_vecFrictionMoveSpeed.y + invMass * (*outImp1) * (k * ny);
                            newVel.z = self->m_vecFrictionMoveSpeed.z + invMass * (*outImp1) * (k * nz);
                            FUN_003562c0(self, &newVel);
                        }
                        return 1;
                    }
                    u8* mi = ((s32)other->m_nModelIndex < D_004CD10C) ? *(u8**)(D_00486518[other->m_nModelIndex]) : NULL;
                    if (mi != NULL && (mi[0x10] == 1 || mi[0x10] == 3) && ((*(u16*)(mi + 0x3A) & 0x6000) != 0)) {
                        FUN_0012ec90(*outImp1, other, &self->m_vecFrictionMoveSpeed, (CVectorPad*)colPoint, 0);
                    } else if ((PhysFlags64(other) & 0x400000000ULL) == 0) {
                        *(u64*)((u8*)other + 0x48) &= ~0x800ULL;
                        *(s32*)(&D_004E4A64[(u32)D_004CD128 * 400]) += 2;
                        D_004CD150 = D_004CD150 + 0x1E + (FUN_00408058() & 0xFFFF) % 0x1E;
                    }
                } else if ((PhysFlags64(other) & 0x400000000ULL) == 0) {
                    *(u64*)((u8*)other + 0x48) &= ~0x800ULL;
                }
                if ((PhysFlags64(other) & 0x400000000ULL) != 0) {
                    *outImp1 = -relVel * self->m_fMass;
                    *outImp2 = 0.0f;
                    if ((PhysFlags64(self) & 0x400000000ULL) == 0) {
                        f32 invMass = 1.0f / self->m_fMass;
                        f32 k = self->m_fElasticity + 1.0f;
                        CVectorPad newVel;
                        newVel.x = self->m_vecFrictionMoveSpeed.x + invMass * (*outImp1) * (k * nx);
                        newVel.y = self->m_vecFrictionMoveSpeed.y + invMass * (*outImp1) * (k * ny);
                        newVel.z = self->m_vecFrictionMoveSpeed.z + invMass * (*outImp1) * (k * nz);
                        FUN_003562c0(self, &newVel);
                    }
                    return 1;
                }
            }
        }
    check_freeze:
        if ((PhysEntFlags(other) & 0x80000000800ULL) != 0) {
            return 0;
        }
        if ((PhysFlags64(other) & 0x400000000ULL) == 0) {
            FUN_00347c28(other);
        }
    }

    if (((PhysEntFlags(self) >> 19) & 1) == 0) {
        if (((PhysEntFlags(other) >> 19) & 1) != 0) {
            f32 r1x = colPoint[0] - self->m_matrix.pos.x;
            f32 r1y = colPoint[1] - self->m_matrix.pos.y;
            f32 r1z = colPoint[2] - self->m_matrix.pos.z;
            f32 w1x = self->m_vecTurnSpeed.x + self->m_vecTurnFriction.x;
            f32 w1y = self->m_vecTurnSpeed.y + self->m_vecTurnFriction.y;
            f32 w1z = self->m_vecTurnSpeed.z + self->m_vecTurnFriction.z;
            f32 dx = r1x - com1x, dy = r1y - com1y, dz = r1z - com1z;
            f32 nx = colPoint[8], ny = colPoint[9], nz = colPoint[10];
            f32 cx = dy * nz - dz * ny, cy = -dx * nz + dz * nx, cz = dx * ny - dy * nx;
            f32 m2 = other->m_fMass * scale2;
            f32 v1 = ((w1y * r1z - w1z * r1y) + self->m_vecFrictionMoveSpeed.x + self->m_vecMoveFriction.x) * nx +
                     ((-w1x * r1z + w1z * r1x) + self->m_vecFrictionMoveSpeed.y + self->m_vecMoveFriction.y) * ny +
                     ((w1x * r1y - w1y * r1x) + self->m_vecFrictionMoveSpeed.z + self->m_vecMoveFriction.z) * nz;
            f32 v2 = other->m_vecFrictionMoveSpeed.x * nx + other->m_vecFrictionMoveSpeed.y * ny + other->m_vecFrictionMoveSpeed.z * nz;
            f32 m1 = 1.0f / (1.0f / (self->m_fMass * scale1) + (cx * cx + cy * cy + cz * cz) / (self->m_fTurnMass * scale1));
            f32 vAvg = (m1 * v1 + m2 * v2) / (m1 + m2);
            if (v1 - vAvg >= 0.0f) {
                return 0;
            }
            f32 elast = (self->m_fElasticity + other->m_fElasticity) * 0.5f;
            f32 tv1 = (((PhysEntFlags(self) >> 33) & 1) == 0) ? -(v1 - vAvg) * elast + vAvg : vAvg;
            f32 tv2 = (((PhysEntFlags(other) >> 33) & 1) == 0) ? (vAvg - v2) * elast + vAvg : vAvg;
            f32 imp2 = (v2 - tv2) * m2;
            *outImp1 = (tv1 - v1) * m1;
            *outImp2 = imp2;
            f32 s2 = -imp2 / scale2;
            f32 s1 = *outImp1 / scale1;
            f32 j1x = s1 * nx, j1y = s1 * ny, j1z = s1 * nz;
            f32 j2x = s2 * nx, j2y = s2 * ny, j2z = s2 * nz;
            if ((PhysFlags64(self) & 0x400000000ULL) == 0 && !samePed) {
                if (j1z < 0.0f) j1z = 0.0f;
                FUN_00347d20(j1x, j1y, j1z, self);
                FUN_00347e78(j1x, j1y, j1z, r1x, r1y, r1z, self);
            }
            if ((PhysFlags64(other) & 0x400000000ULL) != 0) {
                return 1;
            }
            if (j2z < 0.0f) {
                j2z = 0.0f;
                if (PhysFabs(v1) < 0.01f) {
                    j2x *= 0.5f;
                    j2y *= 0.5f;
                }
            }
            if (samePed) {
                j2x += j2x;
                j2y += j2y;
            }
            FUN_00347d20(j2x, j2y, j2z, other);
            return 1;
        }

        f32 r2x = colPoint[0] - other->m_matrix.pos.x;
        f32 r2y = colPoint[1] - other->m_matrix.pos.y;
        f32 r2z = colPoint[2] - other->m_matrix.pos.z;
        f32 r1x = colPoint[0] - self->m_matrix.pos.x;
        f32 r1y = colPoint[1] - self->m_matrix.pos.y;
        f32 r1z = colPoint[2] - self->m_matrix.pos.z;
        f32 w2x = other->m_vecTurnSpeed.x + other->m_vecTurnFriction.x;
        f32 w2y = other->m_vecTurnSpeed.y + other->m_vecTurnFriction.y;
        f32 w2z = other->m_vecTurnSpeed.z + other->m_vecTurnFriction.z;
        f32 d2x = r2x - com2x, d2y = r2y - com2y, d2z = r2z - com2z;
        f32 d1x = r1x - com1x, d1y = r1y - com1y, d1z = r1z - com1z;
        f32 nx = colPoint[8], ny = colPoint[9], nz = colPoint[10];
        f32 c2x = d2y * nz - d2z * ny, c2y = -d2x * nz + d2z * nx, c2z = d2x * ny - d2y * nx;
        f32 c1x = d1y * nz - d1z * ny, c1y = -d1x * nz + d1z * nx, c1z = d1x * ny - d1y * nx;
        f32 m2 = 1.0f / (1.0f / (other->m_fMass * scale2) + (c2x * c2x + c2y * c2y + c2z * c2z) / (other->m_fTurnMass * scale2));
        f32 m1 = 1.0f / (1.0f / (self->m_fMass * scale1) + (c1x * c1x + c1y * c1y + c1z * c1z) / (self->m_fTurnMass * scale1));
        f32 w1x = self->m_vecTurnSpeed.x + self->m_vecTurnFriction.x;
        f32 w1y = self->m_vecTurnSpeed.y + self->m_vecTurnFriction.y;
        f32 w1z = self->m_vecTurnSpeed.z + self->m_vecTurnFriction.z;
        f32 v1 = ((w1y * r1z - w1z * r1y) + self->m_vecFrictionMoveSpeed.x + self->m_vecMoveFriction.x) * nx +
                 ((-w1x * r1z + w1z * r1x) + self->m_vecFrictionMoveSpeed.y + self->m_vecMoveFriction.y) * ny +
                 ((w1x * r1y - w1y * r1x) + self->m_vecFrictionMoveSpeed.z + self->m_vecMoveFriction.z) * nz;
        f32 v2 = ((w2y * r2z - w2z * r2y) + other->m_vecFrictionMoveSpeed.x + other->m_vecMoveFriction.x) * nx +
                 ((-w2x * r2z + w2z * r2x) + other->m_vecFrictionMoveSpeed.y + other->m_vecMoveFriction.y) * ny +
                 ((w2x * r2y - w2y * r2x) + other->m_vecFrictionMoveSpeed.z + other->m_vecMoveFriction.z) * nz;
        f32 vAvg = (m1 * v1 + m2 * v2) / (m1 + m2);
        if (v1 - vAvg >= 0.0f) {
            return 0;
        }
        f32 elast = (self->m_fElasticity + other->m_fElasticity) * 0.5f;
        f32 tv1 = (((PhysEntFlags(self) >> 33) & 1) == 0) ? -(v1 - vAvg) * elast + vAvg : vAvg;
        f32 tv2 = (((PhysEntFlags(other) >> 33) & 1) == 0) ? (vAvg - v2) * elast + vAvg : vAvg;
        f32 imp2 = (v2 - tv2) * m2;
        *outImp1 = (tv1 - v1) * m1;
        *outImp2 = imp2;
        f32 s2 = -imp2 / scale2;
        f32 s1 = *outImp1 / scale1;
        f32 j1x = s1 * nx, j1y = s1 * ny, j1z = s1 * nz;
        f32 j2x = s2 * nx, j2y = s2 * ny, j2z = s2 * nz;

        if ((PhysEntFlags(self) & 0xE) == 4 && ((PhysEntFlags(self) >> 33) & 1) == 0) {
            if (nz < 0.7f) j1z *= 0.3f;
            if ((PhysEntFlags(self) & 0x1F0) == 0) {
                r1x *= 0.8f; r1y *= 0.8f; r1z *= 0.8f;
            }
            if (D_004CD2D1 != 0) {
                FUN_00348790(j1x * -0.3f, j1y * -0.3f, j1z * -0.3f, self);
                FUN_00348808(j1x * -0.3f, j1y * -0.3f, j1z * -0.3f, r1x, r1y, r1z, self);
            }
        }
        if ((PhysEntFlags(other) & 0xE) == 4 && ((PhysEntFlags(other) >> 33) & 1) == 0) {
            if (-nz < 0.7f) j2z *= 0.3f;
            if ((PhysEntFlags(other) & 0x1F0) == 0) {
                r2x *= 0.8f; r2y *= 0.8f; r2z *= 0.8f;
            }
            if (D_004CD2D1 != 0) {
                FUN_00348790(j2x * -0.3f, j2y * -0.3f, j2z * -0.3f, self);
                FUN_00348808(j2x * -0.3f, j2y * -0.3f, j2z * -0.3f, r2x, r2y, r2z, self);
            }
        }
        if ((PhysFlags64(self) & 0x400000000ULL) == 0) {
            FUN_00347d20(j1x, j1y, j1z, self);
            FUN_00347e78(j1x, j1y, j1z, r1x, r1y, r1z, self);
        }
        if ((PhysFlags64(other) & 0x400000000ULL) != 0) {
            return 1;
        }
        if (((PhysEntFlags(other) >> 15) & 1) != 0) {
            CVectorPad negVel;
            negVel.x = -other->m_vecFrictionMoveSpeed.x;
            negVel.y = -other->m_vecFrictionMoveSpeed.y;
            negVel.z = -other->m_vecFrictionMoveSpeed.z;
            FUN_003562c0(other, &negVel);
            other->m_vecTurnSpeed.x = -other->m_vecTurnSpeed.x;
            other->m_vecTurnSpeed.y = -other->m_vecTurnSpeed.y;
            other->m_vecTurnSpeed.z = -other->m_vecTurnSpeed.z;
            typedef void (*VFn)(CPhysical*);
            ((VFn)((void**)other->m_vtable)[0x68 / 4])(other);
            ((VFn)((void**)other->m_vtable)[0x64 / 4])(other);
            negVel.x = -other->m_vecFrictionMoveSpeed.x;
            negVel.y = -other->m_vecFrictionMoveSpeed.y;
            negVel.z = -other->m_vecFrictionMoveSpeed.z;
            FUN_003562c0(other, &negVel);
            other->m_vecTurnSpeed.x = -other->m_vecTurnSpeed.x;
            other->m_vecTurnSpeed.y = -other->m_vecTurnSpeed.y;
            other->m_vecTurnSpeed.z = -other->m_vecTurnSpeed.z;
            *(u64*)((u8*)other + 0x48) &= ~0x8000ULL;
        }
        FUN_00347d20(j2x, j2y, j2z, other);
        FUN_00347e78(j2x, j2y, j2z, r2x, r2y, r2z, other);
        return 1;
    } else if (((PhysEntFlags(other) >> 19) & 1) != 0) {
        f32 m1 = self->m_fMass;
        f32 m2 = other->m_fMass;
        f32 nx = colPoint[8], ny = colPoint[9], nz = colPoint[10];
        f32 v2 = other->m_vecFrictionMoveSpeed.x * nx + other->m_vecFrictionMoveSpeed.y * ny + other->m_vecFrictionMoveSpeed.z * nz;
        f32 v1 = self->m_vecFrictionMoveSpeed.x * nx + self->m_vecFrictionMoveSpeed.y * ny + self->m_vecFrictionMoveSpeed.z * nz;
        bool bothPeds = false;
        f32 vAvg;
        if ((PhysEntFlags(self) & 0xE) == 6 && *(s32*)((u8*)self + 0x8C4) == 0xB) {
            bothPeds = true;
            vAvg = ((m1 + m1) * v1 + m2 * v2) / (m1 + m1 + m2);
        } else {
            vAvg = (v2 < 0.0f) ? v2 : 0.0f;
        }
        if (v1 - vAvg >= 0.0f) {
            return 0;
        }
        f32 elast = (self->m_fElasticity + other->m_fElasticity) * 0.5f;
        f32 tv1 = (((PhysEntFlags(self) >> 33) & 1) == 0) ? -(v1 - vAvg) * elast + vAvg : vAvg;
        f32 imp1 = (tv1 - v1) * m1;
        *outImp1 = imp1;
        if ((PhysFlags64(self) & 0x400000000ULL) == 0) {
            FUN_00347d20(imp1 * nx, imp1 * ny, imp1 * nz, self);
        }
        if (!bothPeds || v2 - vAvg >= 0.0f) {
            return 1;
        }
        f32 tv2 = (((PhysEntFlags(other) >> 33) & 1) == 0) ? -(v2 - vAvg) * elast + vAvg : vAvg;
        f32 imp2 = (v2 - tv2) * m2;
        *outImp2 = imp2;
        if ((PhysFlags64(other) & 0x400000000ULL) == 0) {
            FUN_00347d20(-imp2 * nx, -imp2 * ny, -imp2 * nz, other);
        }
        return 1;
    } else {
        f32 r2x = colPoint[0] - other->m_matrix.pos.x;
        f32 r2y = colPoint[1] - other->m_matrix.pos.y;
        f32 r2z = colPoint[2] - other->m_matrix.pos.z;
        f32 w2x = other->m_vecTurnSpeed.x + other->m_vecTurnFriction.x;
        f32 w2y = other->m_vecTurnSpeed.y + other->m_vecTurnFriction.y;
        f32 w2z = other->m_vecTurnSpeed.z + other->m_vecTurnFriction.z;
        f32 d2x = r2x - com2x, d2y = r2y - com2y, d2z = r2z - com2z;
        f32 nx = colPoint[8], ny = colPoint[9], nz = colPoint[10];
        f32 c2x = d2y * nz - d2z * ny, c2y = -d2x * nz + d2z * nx, c2z = d2x * ny - d2y * nx;
        f32 m1 = self->m_fMass * scale1;
        f32 v1 = self->m_vecFrictionMoveSpeed.x * nx + self->m_vecFrictionMoveSpeed.y * ny + self->m_vecFrictionMoveSpeed.z * nz;
        f32 m2 = 1.0f / (1.0f / (other->m_fMass * scale2) + (c2x * c2x + c2y * c2y + c2z * c2z) / (other->m_fTurnMass * scale2));
        f32 v2 = ((w2y * r2z - w2z * r2y) + other->m_vecFrictionMoveSpeed.x + other->m_vecMoveFriction.x) * nx +
                 ((-w2x * r2z + w2z * r2x) + other->m_vecFrictionMoveSpeed.y + other->m_vecMoveFriction.y) * ny +
                 ((w2x * r2y - w2y * r2x) + other->m_vecFrictionMoveSpeed.z + other->m_vecMoveFriction.z) * nz;
        f32 vAvg = bFlag ? v2 : (m1 * v1 + m2 * v2) / (m1 + m2);
        if (v1 - vAvg >= 0.0f) {
            return 0;
        }
        f32 elast = (self->m_fElasticity + other->m_fElasticity) * 0.5f;
        f32 tv1 = (((PhysEntFlags(self) >> 33) & 1) == 0) ? -(v1 - vAvg) * elast + vAvg : vAvg;
        f32 tv2 = (((PhysEntFlags(other) >> 33) & 1) == 0) ? (vAvg - v2) * elast + vAvg : vAvg;
        f32 imp2 = (v2 - tv2) * m2;
        *outImp1 = (tv1 - v1) * m1;
        *outImp2 = imp2;
        f32 s1 = *outImp1 / scale1;
        f32 s2 = -(imp2 / scale2);
        f32 j1x = s1 * nx, j1y = s1 * ny, j1z = s1 * nz;
        f32 j2x = s2 * nx, j2y = s2 * ny, j2z = s2 * nz;
        if ((PhysFlags64(self) & 0x400000000ULL) == 0) {
            if (j1z < 0.0f) j1z = 0.0f;
            if (bSamePed2) {
                j1x += j1x; j1y += j1y;
            }
            FUN_00347d20(j1x, j1y, j1z, self);
        }
        if ((PhysFlags64(other) & 0x400000000ULL) != 0 || bSamePed2) {
            return 1;
        }
        FUN_00347d20(j2x, j2y, j2z, other);
        FUN_00347e78(j2x, j2y, j2z, r2x, r2y, r2z, other);
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034b128);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_0034d670(CPhysical* self, CPhysical* other, f32* colPoint, f32* outImpulse, CVector* outMoveImpulse, CVector* outTurnImpulse) {
    if (self == D_004CD2D8 || other == D_004CD2D8) {
        return 0;
    }
    if ((s32)self->m_nModelIndex == (s32)*(u16*)(D_0048A040 + 0xF4)) {
        if (other != FUN_0024a430()) {
            *((u8*)self + 0x1DB) = 0;
        }
    }
    u64 entFlags = PhysEntFlags(self);
    if ((entFlags >> 19) & 1) {
        f32 dot = self->m_vecFrictionMoveSpeed.x * colPoint[8] +
                  self->m_vecFrictionMoveSpeed.y * colPoint[9] +
                  self->m_vecFrictionMoveSpeed.z * colPoint[10];
        if (dot >= 0.0f) {
            return 0;
        }
        f32 imp = -dot * self->m_fMass;
        *outImpulse = imp;
        f32 invMass = 1.0f / self->m_fMass;
        CVectorPad newSpeed;
        newSpeed.x = self->m_vecFrictionMoveSpeed.x + invMass * imp * colPoint[8];
        newSpeed.y = self->m_vecFrictionMoveSpeed.y + invMass * imp * colPoint[9];
        newSpeed.z = self->m_vecFrictionMoveSpeed.z + invMass * imp * colPoint[10];
        FUN_003562c0(self, &newSpeed);
        return 1;
    }

    f32 rx = colPoint[0] - self->m_matrix.pos.x;
    f32 ry = colPoint[1] - self->m_matrix.pos.y;
    f32 rz = colPoint[2] - self->m_matrix.pos.z;
    f32 nx = colPoint[8];
    f32 ny = colPoint[9];
    f32 nz = colPoint[10];

    f32 wx = self->m_vecTurnSpeed.x + self->m_vecTurnFriction.x;
    f32 wy = self->m_vecTurnSpeed.y + self->m_vecTurnFriction.y;
    f32 wz = self->m_vecTurnSpeed.z + self->m_vecTurnFriction.z;

    f32 vx = (wy * rz - wz * ry) + self->m_vecFrictionMoveSpeed.x + self->m_vecMoveFriction.x;
    f32 vy = (-wx * rz + wz * rx) + self->m_vecFrictionMoveSpeed.y + self->m_vecMoveFriction.y;
    f32 vz = (wx * ry - wy * rx) + self->m_vecFrictionMoveSpeed.z + self->m_vecMoveFriction.z;

    f32 relVel = vx * nx + vy * ny + vz * nz;
    if (relVel >= 0.0f) {
        return 0;
    }

    f32 comX = self->m_matrix.right.x * self->m_vecCentreOfMass.x +
               self->m_matrix.up.x * self->m_vecCentreOfMass.y +
               self->m_matrix.at.x * self->m_vecCentreOfMass.z;
    f32 comY = self->m_matrix.right.y * self->m_vecCentreOfMass.x +
               self->m_matrix.up.y * self->m_vecCentreOfMass.y +
               self->m_matrix.at.y * self->m_vecCentreOfMass.z;
    f32 comZ = self->m_matrix.right.z * self->m_vecCentreOfMass.x +
               self->m_matrix.up.z * self->m_vecCentreOfMass.y +
               self->m_matrix.at.z * self->m_vecCentreOfMass.z;

    f32 dx = rx - comX;
    f32 dy = ry - comY;
    f32 dz = rz - comZ;
    f32 cx = dy * nz - dz * ny;
    f32 cy = -dx * nz + dz * nx;
    f32 cz = dx * ny - dy * nx;
    f32 effMass = 1.0f / (1.0f / self->m_fMass + (cx * cx + cy * cy + cz * cz) / self->m_fTurnMass);

    s32 mode = 0;
    f32 thresh = D_004CD110 * 0.008f;
    if ((entFlags & 0xE) == 8) {
        mode = 1;
    } else if ((entFlags & 0xE) == 4 && (PhysFlags64(self) & 0x10000000000ULL) == 0) {
        s32 vehSubType = *(s32*)((u8*)self + 0x354);
        f32 mult = 1.0f;
        if ((vehSubType == 6 || vehSubType == 8) && (((entFlags >> 4) & 0x1F) == 4 || ((entFlags >> 4) & 0x1F) == 5)) {
            mult = 1.3f;
            mode = 3;
            thresh *= mult;
        } else if (vehSubType == 1 || vehSubType == 2) {
            mult = 1.2f;
            mode = 4;
            thresh *= mult;
        } else if (self->m_matrix.at.z < -0.3f) {
            mult = 1.1f;
            mode = 2;
            thresh *= mult;
        }
    }

    if (mode == 1 && ((PhysEntFlags(self) >> 20) & 1) == 0 &&
        PhysFabs(self->m_vecFrictionMoveSpeed.x) < thresh &&
        PhysFabs(self->m_vecFrictionMoveSpeed.y) < thresh &&
        PhysFabs(self->m_vecFrictionMoveSpeed.z) < thresh + thresh) {
        *outImpulse = relVel * effMass * -0.98f;
    }

    f32 imp;
    if (mode == 3 &&
        PhysFabs(self->m_vecFrictionMoveSpeed.x) < thresh &&
        PhysFabs(self->m_vecFrictionMoveSpeed.y) < thresh &&
        PhysFabs(self->m_vecFrictionMoveSpeed.z) < thresh + thresh) {
        imp = relVel * effMass * -0.8f;
    } else if (mode == 2 &&
        PhysFabs(self->m_vecFrictionMoveSpeed.x) < thresh &&
        PhysFabs(self->m_vecFrictionMoveSpeed.y) < thresh &&
        PhysFabs(self->m_vecFrictionMoveSpeed.z) < thresh + thresh) {
        imp = relVel * effMass * -0.92f;
    } else if (mode == 4 &&
        PhysFabs(self->m_vecFrictionMoveSpeed.x) < thresh &&
        PhysFabs(self->m_vecFrictionMoveSpeed.y) < thresh &&
        PhysFabs(self->m_vecFrictionMoveSpeed.z) < thresh + thresh) {
        imp = relVel * effMass * -0.8f;
    } else {
        f32 elast = self->m_fElasticity;
        if ((PhysEntFlags(self) & 0xE) == 4) {
            s32 vehSubType = *(s32*)((u8*)self + 0x354);
            if ((vehSubType == 1 || vehSubType == 2) && (*((u8*)colPoint + 0x32) == 0x16 || nz < 0.5f)) {
                elast += elast;
            }
        }
        imp = -(elast + 1.0f) * relVel * effMass;
    }

    *outImpulse = imp;
    f32 jx = imp * nx;
    f32 jy = imp * ny;
    f32 jz = imp * nz;
    f32 invMass = 1.0f / self->m_fMass;
    f32 dvx = invMass * jx;
    f32 dvy = invMass * jy;
    f32 dvz = invMass * jz;

    if ((PhysEntFlags(self) & 0xE) != 4) {
        outMoveImpulse->x += dvx;
        outMoveImpulse->y += dvy;
        outMoveImpulse->z += dvz;
    } else {
        if (((PhysEntFlags(self) >> 33) & 1) == 0 ||
            (self->m_vecFrictionMoveSpeed.x * self->m_vecFrictionMoveSpeed.x +
             self->m_vecFrictionMoveSpeed.y * self->m_vecFrictionMoveSpeed.y +
             self->m_vecFrictionMoveSpeed.z * self->m_vecFrictionMoveSpeed.z <= 0.1f &&
             ((PhysEntFlags(other) & 0xE) == 2 || (PhysFlags64(other) & 0x400000000ULL) != 0))) {
            outMoveImpulse->x += dvx * 1.2f;
            outMoveImpulse->y += dvy * 1.2f;
            outMoveImpulse->z += dvz * 1.2f;
        } else {
            outMoveImpulse->x += dvx;
            outMoveImpulse->y += dvy;
            outMoveImpulse->z += dvz;
        }
        jx *= 0.8f;
        jy *= 0.8f;
        jz *= 0.8f;
    }

    f32 invTurnMass = 1.0f / self->m_fTurnMass;
    outTurnImpulse->x += invTurnMass * (dy * jz - dz * jy);
    outTurnImpulse->y += invTurnMass * (-dx * jz + dz * jx);
    outTurnImpulse->z += invTurnMass * (dx * jy - dy * jx);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034d670);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_0034e0e8(f32 p1, f32 p2, f32 p3, CPhysical* self, CVector* normal, CVector* pos, f32* outImpulse) {
    f32 comp = 1.0f - p2;
    if (comp <= 0.0f) {
        return 1;
    }
    f32 dt = D_004CD110;
    if (3.0f < dt) {
        dt = 3.0f;
    }
    f32 impulseMag = (self->m_fMass * 0.008f) * 2.0f * p1 * comp * dt * p3;
    *outImpulse = impulseMag;
    f32 negMag = -impulseMag;
    CVector impulse;
    impulse.x = negMag * normal->x;
    impulse.y = negMag * normal->y;
    impulse.z = negMag * normal->z;
    FUN_00347d20(impulse.x, impulse.y, impulse.z, self);
    FUN_00347e78(impulse.x, impulse.y, impulse.z, pos->x, pos->y, pos->z, self);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034e0e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_0034e1d8(f32 p1, f32 p2, f32 p3, CPhysical* self, CVector* normal, CVector* pos, CVector* dir, f32* outImpulse) {
    if (1.0f - p2 > 0.0f) {
        if (normal->x * dir->x + normal->y * dir->y + normal->z * dir->z > 0.0f) {
            dir->x = -dir->x;
            dir->y = -dir->y;
            dir->z = -dir->z;
        }
        f32 dt = D_004CD110;
        if (3.0f < dt) {
            dt = 3.0f;
        }
        f32 mag = (self->m_fMass * 0.008f + self->m_fMass * 0.008f) * p1 * (1.0f - p2) * dt * p3;
        *outImpulse = mag;
        if ((PhysFlags64(self) & 0x100000000ULL) != 0) {
            *outImpulse = mag * 0.75f;
        }
        f32 j = *outImpulse;
        FUN_00347d20(j * dir->x, j * dir->y, j * dir->z, self);
        FUN_00347e78(j * dir->x, j * dir->y, j * dir->z, pos->x, pos->y, pos->z, self);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034e1d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_0034e348(f32 p1, f32 p2, CPhysical* self, CVector* normal, CVector* pos, CVector* dir) {
    f32 dt = D_004CD110;
    if (3.0f < dt) {
        dt = 3.0f;
    }
    p1 *= dt;

    f32 wx = self->m_vecTurnSpeed.x + self->m_vecTurnFriction.x;
    f32 wy = self->m_vecTurnSpeed.y + self->m_vecTurnFriction.y;
    f32 wz = self->m_vecTurnSpeed.z + self->m_vecTurnFriction.z;

    f32 vx = (wy * pos->z - wz * pos->y) + self->m_vecFrictionMoveSpeed.x + self->m_vecMoveFriction.x;
    f32 vy = (-wx * pos->z + wz * pos->x) + self->m_vecFrictionMoveSpeed.y + self->m_vecMoveFriction.y;
    f32 vz = (wx * pos->y - wy * pos->x) + self->m_vecFrictionMoveSpeed.z + self->m_vecMoveFriction.z;
    f32 relVel = vx * normal->x + vy * normal->y + vz * normal->z;

    if ((PhysFlags64(self) & 0x100000000ULL) != 0) {
        p1 += p1;
    }

    f32 clamped = D_004887C8;
    if (p1 <= D_004887C8) {
        clamped = p1;
        if (p1 < -D_004887C8) {
            clamped = -D_004887C8;
        }
    }

    f32 impulse = clamped * -(dir->x * normal->x + dir->y * normal->y + dir->z * normal->z);
    if (impulse > 0.0f && relVel + impulse > 0.0f) {
        impulse = (relVel < 0.0f) ? -relVel : 0.0f;
    } else if (impulse < 0.0f && relVel + impulse < 0.0f) {
        impulse = (relVel > 0.0f) ? -relVel : 0.0f;
    }

    f32 comX = self->m_matrix.right.x * self->m_vecCentreOfMass.x +
               self->m_matrix.up.x * self->m_vecCentreOfMass.y +
               self->m_matrix.at.x * self->m_vecCentreOfMass.z;
    f32 comY = self->m_matrix.right.y * self->m_vecCentreOfMass.x +
               self->m_matrix.up.y * self->m_vecCentreOfMass.y +
               self->m_matrix.at.y * self->m_vecCentreOfMass.z;
    f32 comZ = self->m_matrix.right.z * self->m_vecCentreOfMass.x +
               self->m_matrix.up.z * self->m_vecCentreOfMass.y +
               self->m_matrix.at.z * self->m_vecCentreOfMass.z;

    f32 dx = pos->x - comX;
    f32 dy = pos->y - comY;
    f32 dz = pos->z - comZ;

    f32 cx = dy * normal->z - dz * normal->y;
    f32 cy = -dx * normal->z + dz * normal->x;
    f32 cz = dx * normal->y - dy * normal->x;

    f32 j = impulse * (1.0f / (1.0f / self->m_fMass + (cx * cx + cy * cy + cz * cz) / self->m_fTurnMass));
    f32 maxJ = D_004887CC * PhysFabs(p2);
    if (maxJ < j) {
        j = maxJ;
    }
    FUN_00347d20(j * normal->x, j * normal->y, j * normal->z, self);
    FUN_00347e78(j * normal->x, j * normal->y, j * normal->z, pos->x, pos->y, pos->z, self);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034e348);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_0034e770(f32 friction, CPhysical* self, f32* colPoint) {
    if (((PhysEntFlags(self) >> 19) & 1) == 0) {
        f32 rx = colPoint[0] - self->m_matrix.pos.x;
        f32 ry = colPoint[1] - self->m_matrix.pos.y;
        f32 rz = colPoint[2] - self->m_matrix.pos.z;

        f32 wx = self->m_vecTurnSpeed.x + self->m_vecTurnFriction.x;
        f32 wy = self->m_vecTurnSpeed.y + self->m_vecTurnFriction.y;
        f32 wz = self->m_vecTurnSpeed.z + self->m_vecTurnFriction.z;

        f32 vx = (wy * rz - wz * ry) + self->m_vecFrictionMoveSpeed.x + self->m_vecMoveFriction.x;
        f32 vy = (-wx * rz + wz * rx) + self->m_vecFrictionMoveSpeed.y + self->m_vecMoveFriction.y;
        f32 vz = (wx * ry - wy * rx) + self->m_vecFrictionMoveSpeed.z + self->m_vecMoveFriction.z;

        f32 vn = vx * colPoint[8] + vy * colPoint[9] + vz * colPoint[10];
        f32 tx = vx - vn * colPoint[8];
        f32 ty = vy - vn * colPoint[9];
        f32 tz = vz - vn * colPoint[10];
        f32 speed = PhysSqrt(tx * tx + ty * ty + tz * tz);
        if (speed > 0.0f) {
            f32 invSpeed = 1.0f / speed;
            f32 imp = -speed * self->m_fMass;
            f32 maxImp = -(friction * 1.5f * D_004CD110);
            if (imp < maxImp) {
                imp = maxImp;
            }
            f32 jx = imp * invSpeed * tx;
            f32 jy = imp * invSpeed * ty;
            f32 jz = imp * invSpeed * tz;
            FUN_00348790(jx, jy, jz, self);
            FUN_00348808(jx, jy, jz, rx, ry, rz, self);
            if (speed > 0.1f && *((u8*)colPoint + 0x32) != 2 && *((u8*)colPoint + 0x32) != 4) {
                if (FUN_0036c558(*((u8*)colPoint + 0x30)) == 1) {
                    CVector sparkVel;
                    sparkVel.x = speed * (invSpeed * tx * 0.25f);
                    sparkVel.y = speed * (invSpeed * ty * 0.25f);
                    sparkVel.z = speed * (invSpeed * tz * 0.25f);
                    for (s32 i = 0; i < 4; i++) {
                        FUN_001e9040(0, 1, colPoint, &sparkVel, 0, 0, 0, 0, 0);
                    }
                }
            }
            return 1;
        }
    } else {
        f32 vn = self->m_vecFrictionMoveSpeed.x * colPoint[8] +
                 self->m_vecFrictionMoveSpeed.y * colPoint[9] +
                 self->m_vecFrictionMoveSpeed.z * colPoint[10];
        f32 tx = self->m_vecFrictionMoveSpeed.x - vn * colPoint[8];
        f32 ty = self->m_vecFrictionMoveSpeed.y - vn * colPoint[9];
        f32 tz = self->m_vecFrictionMoveSpeed.z - vn * colPoint[10];
        f32 speed = PhysSqrt(tx * tx + ty * ty + tz * tz);
        if (speed > 0.0f) {
            f32 imp = -speed;
            f32 maxImp = -(friction * (D_004CD110 / self->m_fMass));
            if (imp < maxImp) {
                imp = maxImp;
            }
            f32 invSpeed = 1.0f / speed;
            self->m_vecMoveFriction.x += imp * invSpeed * tx;
            self->m_vecMoveFriction.y += imp * invSpeed * ty;
            self->m_vecMoveFriction.z += 0.0f;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034e770);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_0034ec18(f32 friction, CPhysical* self, CPhysical* other, f32* colPoint) {
    if (((PhysEntFlags(self) >> 19) & 1) == 0) {
        if (((PhysEntFlags(other) >> 19) & 1) == 0) {
            f32 r1x = colPoint[0] - self->m_matrix.pos.x;
            f32 r1y = colPoint[1] - self->m_matrix.pos.y;
            f32 r1z = colPoint[2] - self->m_matrix.pos.z;
            f32 r2x = colPoint[0] - other->m_matrix.pos.x;
            f32 r2y = colPoint[1] - other->m_matrix.pos.y;
            f32 r2z = colPoint[2] - other->m_matrix.pos.z;

            f32 w1x = self->m_vecTurnSpeed.x + self->m_vecTurnFriction.x;
            f32 w1y = self->m_vecTurnSpeed.y + self->m_vecTurnFriction.y;
            f32 w1z = self->m_vecTurnSpeed.z + self->m_vecTurnFriction.z;
            f32 v1x = (w1y * r1z - w1z * r1y) + self->m_vecFrictionMoveSpeed.x + self->m_vecMoveFriction.x;
            f32 v1y = (-w1x * r1z + w1z * r1x) + self->m_vecFrictionMoveSpeed.y + self->m_vecMoveFriction.y;
            f32 v1z = (w1x * r1y - w1y * r1x) + self->m_vecFrictionMoveSpeed.z + self->m_vecMoveFriction.z;

            f32 w2x = other->m_vecTurnSpeed.x + other->m_vecTurnFriction.x;
            f32 w2y = other->m_vecTurnSpeed.y + other->m_vecTurnFriction.y;
            f32 w2z = other->m_vecTurnSpeed.z + other->m_vecTurnFriction.z;
            f32 v2x = (w2y * r2z - w2z * r2y) + other->m_vecFrictionMoveSpeed.x + other->m_vecMoveFriction.x;
            f32 v2y = (-w2x * r2z + w2z * r2x) + other->m_vecFrictionMoveSpeed.y + other->m_vecMoveFriction.y;
            f32 v2z = (w2x * r2y - w2y * r2x) + other->m_vecFrictionMoveSpeed.z + other->m_vecMoveFriction.z;

            f32 nx = colPoint[8], ny = colPoint[9], nz = colPoint[10];
            f32 vn1 = v1x * nx + v1y * ny + v1z * nz;
            f32 t1x = v1x - vn1 * nx, t1y = v1y - vn1 * ny, t1z = v1z - vn1 * nz;
            f32 vn2 = v2x * nx + v2y * ny + v2z * nz;
            f32 t2x = v2x - vn2 * nx, t2y = v2y - vn2 * ny, t2z = v2z - vn2 * nz;

            f32 s1 = PhysSqrt(t1x * t1x + t1y * t1y + t1z * t1z);
            f32 s2 = PhysSqrt(t2x * t2x + t2y * t2y + t2z * t2z);
            if (s1 != 0.0f) {
                f32 inv = 1.0f / s1;
                t1x *= inv; t1y *= inv; t1z *= inv;
            }
            f32 c2x = r2y * t1z - r2z * t1y, c2y = -r2x * t1z + r2z * t1x, c2z = r2x * t1y - r2y * t1x;
            f32 c1x = r1y * t1z - r1z * t1y, c1y = -r1x * t1z + r1z * t1x, c1z = r1x * t1y - r1y * t1x;
            f32 m2 = 1.0f / (1.0f / other->m_fMass + (c2x * c2x + c2y * c2y + c2z * c2z) / other->m_fTurnMass);
            f32 m1 = 1.0f / (1.0f / self->m_fMass + (c1x * c1x + c1y * c1y + c1z * c1z) / self->m_fTurnMass);
            f32 avg = (m1 * s1 + m2 * s2) / (m1 + m2);
            if (s1 - avg > 0.0f) {
                f32 maxJ = friction * D_004CD110;
                f32 j2 = (avg - s2) * m2;
                f32 j1 = (avg - s1) * m1;
                if (j1 < -maxJ) j1 = -maxJ;
                if (j2 > maxJ) j2 = maxJ;
                FUN_00348790(j1 * t1x, j1 * t1y, j1 * t1z, self);
                FUN_00348808(j1 * t1x, j1 * t1y, j1 * t1z, r1x, r1y, r1z, self);
                FUN_00348790(j2 * t1x, j2 * t1y, j2 * t1z, other);
                FUN_00348808(j2 * t1x, j2 * t1y, j2 * t1z, r2x, r2y, r2z, other);
                return 1;
            }
        } else {
            if ((PhysEntFlags(self) & 0xE) == 4) {
                return 0;
            }
            f32 r1x = colPoint[0] - self->m_matrix.pos.x;
            f32 r1y = colPoint[1] - self->m_matrix.pos.y;
            f32 r1z = colPoint[2] - self->m_matrix.pos.z;
            f32 w1x = self->m_vecTurnSpeed.x + self->m_vecTurnFriction.x;
            f32 w1y = self->m_vecTurnSpeed.y + self->m_vecTurnFriction.y;
            f32 w1z = self->m_vecTurnSpeed.z + self->m_vecTurnFriction.z;
            f32 v1x = (w1y * r1z - w1z * r1y) + self->m_vecFrictionMoveSpeed.x + self->m_vecMoveFriction.x;
            f32 v1y = (-w1x * r1z + w1z * r1x) + self->m_vecFrictionMoveSpeed.y + self->m_vecMoveFriction.y;
            f32 v1z = (w1x * r1y - w1y * r1x) + self->m_vecFrictionMoveSpeed.z + self->m_vecMoveFriction.z;
            f32 nx = colPoint[8], ny = colPoint[9], nz = colPoint[10];
            f32 vn1 = v1x * nx + v1y * ny + v1z * nz;
            f32 t1x = v1x - vn1 * nx, t1y = v1y - vn1 * ny, t1z = v1z - vn1 * nz;
            f32 vn2 = other->m_vecFrictionMoveSpeed.x * nx + other->m_vecFrictionMoveSpeed.y * ny + other->m_vecFrictionMoveSpeed.z * nz;
            f32 t2x = other->m_vecFrictionMoveSpeed.x - vn2 * nx;
            f32 t2y = other->m_vecFrictionMoveSpeed.y - vn2 * ny;
            f32 t2z = other->m_vecFrictionMoveSpeed.z - vn2 * nz;
            f32 s1 = PhysSqrt(t1x * t1x + t1y * t1y + t1z * t1z);
            f32 s2 = PhysSqrt(t2x * t2x + t2y * t2y + t2z * t2z);
            if (s1 != 0.0f) {
                f32 inv = 1.0f / s1;
                t1x *= inv; t1y *= inv; t1z *= inv;
            }
            f32 c1x = r1y * t1z - r1z * t1y, c1y = -r1x * t1z + r1z * t1x, c1z = r1x * t1y - r1y * t1x;
            f32 m1 = 1.0f / (1.0f / self->m_fMass + (c1x * c1x + c1y * c1y + c1z * c1z) / self->m_fTurnMass);
            f32 m2 = other->m_fMass;
            f32 avg = (m1 * s1 + m2 * s2) / (m1 + m2);
            if (s1 - avg > 0.0f) {
                f32 maxJ = friction * D_004CD110;
                f32 j2 = (avg - s2) * m2;
                f32 j1 = (avg - s1) * m1;
                if (j1 < -maxJ) j1 = -maxJ;
                if (j2 > maxJ) j2 = maxJ;
                FUN_00348790(j1 * t1x, j1 * t1y, j1 * t1z, self);
                FUN_00348808(j1 * t1x, j1 * t1y, j1 * t1z, r1x, r1y, r1z, self);
                FUN_00348790(j2 * t1x, j2 * t1y, j2 * t1z, other);
                return 1;
            }
        }
    } else if (((PhysEntFlags(other) >> 19) & 1) == 0) {
        u64 type = PhysEntFlags(other) & 0xE;
        if (type == 4) {
            return 0;
        }
        if (type == 0xE) {
            u32* objInfo = *(u32**)((u8*)other + 0x160);
            typedef s32 (*VFn)(u32*, void*);
            if (((VFn)((void**)objInfo[0x84 / 4])[0x0C / 4])(objInfo, (void*)0x00470C20) != 0) {
                return 0;
            }
        }
        f32 r2x = colPoint[0] - other->m_matrix.pos.x;
        f32 r2y = colPoint[1] - other->m_matrix.pos.y;
        f32 r2z = colPoint[2] - other->m_matrix.pos.z;
        f32 w2x = other->m_vecTurnSpeed.x + other->m_vecTurnFriction.x;
        f32 w2y = other->m_vecTurnSpeed.y + other->m_vecTurnFriction.y;
        f32 w2z = other->m_vecTurnSpeed.z + other->m_vecTurnFriction.z;
        f32 v2x = (w2y * r2z - w2z * r2y) + other->m_vecFrictionMoveSpeed.x + other->m_vecMoveFriction.x;
        f32 v2y = (-w2x * r2z + w2z * r2x) + other->m_vecFrictionMoveSpeed.y + other->m_vecMoveFriction.y;
        f32 v2z = (w2x * r2y - w2y * r2x) + other->m_vecFrictionMoveSpeed.z + other->m_vecMoveFriction.z;
        f32 nx = colPoint[8], ny = colPoint[9], nz = colPoint[10];
        f32 vn1 = self->m_vecFrictionMoveSpeed.x * nx + self->m_vecFrictionMoveSpeed.y * ny + self->m_vecFrictionMoveSpeed.z * nz;
        f32 t1x = self->m_vecFrictionMoveSpeed.x - vn1 * nx;
        f32 t1y = self->m_vecFrictionMoveSpeed.y - vn1 * ny;
        f32 t1z = self->m_vecFrictionMoveSpeed.z - vn1 * nz;
        f32 vn2 = v2x * nx + v2y * ny + v2z * nz;
        f32 t2x = v2x - vn2 * nx, t2y = v2y - vn2 * ny, t2z = v2z - vn2 * nz;
        f32 s1 = PhysSqrt(t1x * t1x + t1y * t1y + t1z * t1z);
        f32 s2 = PhysSqrt(t2x * t2x + t2y * t2y + t2z * t2z);
        if (s1 != 0.0f) {
            f32 inv = 1.0f / s1;
            t1x *= inv; t1y *= inv; t1z *= inv;
        }
        f32 c2x = r2y * t1z - r2z * t1y, c2y = -r2x * t1z + r2z * t1x, c2z = r2x * t1y - r2y * t1x;
        f32 m1 = self->m_fMass;
        f32 m2 = 1.0f / (1.0f / other->m_fMass + (c2x * c2x + c2y * c2y + c2z * c2z) / other->m_fTurnMass);
        f32 avg = (m1 * s1 + m2 * s2) / (m1 + m2);
        if (s1 - avg > 0.0f) {
            f32 maxJ = friction * D_004CD110;
            f32 j2 = (avg - s2) * m2;
            f32 j1 = (avg - s1) * m1;
            if (j1 < -maxJ) j1 = -maxJ;
            if (j2 > maxJ) j2 = maxJ;
            FUN_00348790(j1 * t1x, j1 * t1y, j1 * t1z, self);
            FUN_00348790(j2 * t1x, j2 * t1y, j2 * t1z, other);
            FUN_00348808(j2 * t1x, j2 * t1y, j2 * t1z, r2x, r2y, r2z, other);
            return 1;
        }
    } else {
        f32 nx = colPoint[8], ny = colPoint[9], nz = colPoint[10];
        f32 vn1 = self->m_vecFrictionMoveSpeed.x * nx + self->m_vecFrictionMoveSpeed.y * ny + self->m_vecFrictionMoveSpeed.z * nz;
        f32 t1x = self->m_vecFrictionMoveSpeed.x - vn1 * nx;
        f32 t1y = self->m_vecFrictionMoveSpeed.y - vn1 * ny;
        f32 t1z = self->m_vecFrictionMoveSpeed.z - vn1 * nz;
        f32 vn2 = other->m_vecFrictionMoveSpeed.x * nx + other->m_vecFrictionMoveSpeed.y * ny + other->m_vecFrictionMoveSpeed.z * nz;
        f32 t2x = other->m_vecFrictionMoveSpeed.x - vn2 * nx;
        f32 t2y = other->m_vecFrictionMoveSpeed.y - vn2 * ny;
        f32 t2z = other->m_vecFrictionMoveSpeed.z - vn2 * nz;
        f32 s1 = PhysSqrt(t1x * t1x + t1y * t1y + t1z * t1z);
        f32 s2 = PhysSqrt(t2x * t2x + t2y * t2y + t2z * t2z);
        if (s1 != 0.0f) {
            f32 inv = 1.0f / s1;
            t1x *= inv; t1y *= inv; t1z *= inv;
        }
        f32 m1 = self->m_fMass;
        f32 m2 = other->m_fMass;
        f32 avg = (m1 * s1 + m2 * s2) / (m1 + m2);
        if (s1 - avg > 0.0f) {
            f32 maxJ = friction * D_004CD110;
            f32 j1 = (avg - s1) * m1;
            f32 j2 = (avg - s2) * m2;
            if (j1 < -maxJ) j1 = -maxJ;
            if (j2 > maxJ) j2 = maxJ;
            FUN_00348790(j1 * t1x, j1 * t1y, j1 * t1z, self);
            FUN_00348790(j2 * t1x, j2 * t1y, j2 * t1z, other);
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034ec18);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_0034fbb8(f32 mult, CPhysical* self, f32* colPoint) {
    if ((PhysEntFlags(self) & 0xE) == 0xE) {
        u32* objInfo = *(u32**)((u8*)self + 0x160);
        if ((*objInfo & 1) == 0) {
            *objInfo |= 1;
            typedef s32 (*VFn)(u32*);
            s32 t = ((VFn)((void**)objInfo[0x21])[0x24 / 4])(objInfo);
            if (t == 2 || ((VFn)((void**)objInfo[0x21])[0x24 / 4])(objInfo) == 3) {
                // Sound/particle tree lookup (call stripped in retail)
                (void)mult;
                (void)colPoint;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034fbb8);
#endif

static inline void RecordBestCollision(CPhysical* self, CPhysical* other, f32 imp, u8* cp, u8 partByte) {
    if (*(f32*)((u8*)self + 0x10C) < imp) {
        *(CEntity**)((u8*)self + 0x150) = other;
        *(u16*)((u8*)self + 0x132) = (u16)partByte;
        *(f32*)((u8*)self + 0x10C) = imp;
        FUN_0036d480(other, (u8*)self + 0x150);
        *(CVectorPad*)((u8*)self + 0x120) = *(CVectorPad*)(cp + 0x20);
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_0034fd60(CPhysical* self, CPtrListDoubleLink* sectorLists) {
    if (D_006F3380 == 0) {
        D_006F3380 = 1;
    }
    s32 listIdx = 11;
    s32 ret = 0;
    u8* colModel = *(u8**)(*(u8**)(D_00486518[self->m_nModelIndex]) + 0x14);
    f32 cx = *(f32*)(colModel + 0x0);
    f32 cy = *(f32*)(colModel + 0x4);
    f32 cz = *(f32*)(colModel + 0x8);
    CVector center;
    center.x = self->m_matrix.right.x * cx + self->m_matrix.up.x * cy + self->m_matrix.at.x * cz + self->m_matrix.pos.x;
    center.y = self->m_matrix.right.y * cx + self->m_matrix.up.y * cy + self->m_matrix.at.y * cz + self->m_matrix.pos.y;
    center.z = self->m_matrix.right.z * cx + self->m_matrix.up.z * cy + self->m_matrix.at.z * cz + self->m_matrix.pos.z;
    f32 radius = *(f32*)(colModel + 0xC) + 1.0f;

    CPtrListDoubleLink* curList = sectorLists;
    if ((PhysEntFlags(self) & 0xE) == 0xE) {
        listIdx = 10;
        curList = sectorLists + 1;
    }

    while (--listIdx != -1) {
        CPtrNodeDoubleLink* node = curList->m_pNode;
        curList++;
        while (node != NULL) {
            CPhysical* other = (CPhysical*)node->pItem;
            node = node->pPrev;
            if (self == D_004CD2D8 || other == D_004CD2D8 ||
                ((PhysEntFlags(other) >> 23) & 1) == 0 ||
                other->m_n54 == (s16)D_00486468 || other == self) {
                continue;
            }

            if (FUN_003c4170(radius, other, &center) == 0) {
                if ((PhysEntFlags(self) & 0xE) == 8 && *(CPhysical**)((u8*)self + 0x1BC) == other) {
                    *(CPhysical**)((u8*)self + 0x1BC) = NULL;
                } else if ((PhysEntFlags(other) & 0xE) == 8 && *(CPhysical**)((u8*)other + 0x1BC) == self && *(CPhysical**)((u8*)other + 0x1C0) != self) {
                    *(CPhysical**)((u8*)other + 0x1BC) = NULL;
                } else if ((PhysEntFlags(self) & 0xE) == 6 && *(CPhysical**)((u8*)self + 0x854) == other) {
                    *(CPhysical**)((u8*)self + 0x854) = NULL;
                } else if ((PhysEntFlags(other) & 0xE) == 6 && *(CPhysical**)((u8*)other + 0x854) == self) {
                    *(CPhysical**)((u8*)other + 0x854) = NULL;
                }
                continue;
            }

            *(u64*)((u8*)self + 0xE8) &= ~0x100000000000ULL;
            bool skip = false;
            u64 otherType = PhysEntFlags(other) & 0xE;
            u64 selfType = PhysEntFlags(self) & 0xE;

            if (otherType != 2) {
                if (selfType == 8 && ((*(u64*)((u8*)self + 0x1E0) >> 25) & 1) != 0 && (otherType == 4 || otherType == 6) && self->m_matrix.at.z < 0.66f) {
                    skip = true;
                    *(CPhysical**)((u8*)self + 0x1BC) = other;
                    *(u64*)((u8*)self + 0xE8) |= 0x100000000000ULL;
                } else if (otherType == 8 && ((*(u64*)((u8*)other + 0x1E0) >> 25) & 1) != 0 && (selfType == 4 || selfType == 6) && other->m_matrix.at.z < 0.66f) {
                    skip = true;
                    *(u64*)((u8*)self + 0xE8) |= 0x100000000000ULL;
                    *(CPhysical**)((u8*)other + 0x1BC) = self;
                } else if (selfType == 8 && *((u8*)self + 0x1DA) == 4 && otherType == 8 && *((u8*)other + 0x1DA) == 4) {
                    skip = true;
                    *(u64*)((u8*)self + 0xE8) |= 0x100000000000ULL;
                } else if (selfType == 8 && otherType == 4) {
                    if (self->m_nModelIndex == 0x137) {
                        skip = true;
                    } else if (*((u8*)self + 0x1DC) == 3 || ((*(u64*)((u8*)self + 0x1E0) >> 22) & 1) != 0 || (PhysEntFlags(self) & 0x80000000800ULL) == 0) {
                        if (*(CPhysical**)((u8*)self + 0x1BC) == other) {
                            skip = true;
                        } else if (*((u8*)self + 0x1D9) < 3) {
                            skip = true;
                            *(CPhysical**)((u8*)self + 0x1BC) = other;
                        }
                    }
                } else if (selfType == 4 && otherType == 8) {
                    if (other->m_nModelIndex == 0x137) {
                        skip = true;
                    } else if (*((u8*)other + 0x1DC) == 3 || ((*(u64*)((u8*)other + 0x1E0) >> 22) & 1) != 0 || (PhysEntFlags(other) & 0x80000000800ULL) == 0) {
                        if (*(CPhysical**)((u8*)other + 0x1BC) == self || *((u8*)other + 0x1D9) < 3) {
                            skip = true;
                        }
                    }
                } else if ((self->m_nModelIndex == 0x156 && otherType == 6 && other->m_matrix.pos.z > self->m_matrix.pos.z) ||
                           (other->m_nModelIndex == 0x156 && selfType == 6 && other->m_matrix.pos.z < self->m_matrix.pos.z)) {
                    skip = true;
                } else if ((self->m_nModelIndex == 0x159 && otherType == 6 && *(s32*)((u8*)other + 0x8C4) == 0x3A) ||
                           (other->m_nModelIndex == 0x159 && selfType == 6 && *(s32*)((u8*)self + 0x8C4) == 0x3A)) {
                    skip = true;
                    *(u64*)((u8*)self + 0xE8) |= 0x100000000000ULL;
                } else if (selfType == 6) {
                    if (*(CPhysical**)((u8*)self + 0x854) == other || (*(u64*)((u8*)self + 0x130) & 1) == 0) {
                        skip = true;
                        *(u64*)((u8*)self + 0xE8) |= 0x100000000000ULL;
                    }
                } else if (otherType == 6) {
                    if (*(CPhysical**)((u8*)other + 0x854) == self || (*(u64*)((u8*)other + 0x130) & 1) == 0) {
                        skip = true;
                        *(u64*)((u8*)self + 0xE8) |= 0x100000000000ULL;
                    }
                }
            }

            if (skip) {
                continue;
            }

            other->m_n54 = (s16)D_00486468;
            typedef s32 (*ColFn)(CPhysical*, CPhysical*, void*);
            s32 numCols = ((ColFn)((void**)self->m_vtable)[0x6C / 4])(self, other, D_006F2B80);
            if (numCols <= 0) {
                continue;
            }

            ret = 1;
            u8* colBase = D_006F2B80;
            if (((PhysEntFlags(self) >> 20) & 1) == 0) {
                if (((PhysEntFlags(other) >> 20) & 1) == 0) {
                    f32 imp1 = -1.0f, imp2 = -1.0f;
                    for (s32 i = 0; i < numCols; i++) {
                        u8* cp = colBase + i * 0x40;
                        if (FUN_0034b128(self, other, (f32*)cp, &imp1, &imp2) != 0) {
                            RecordBestCollision(self, other, imp1, cp, cp[0x31]);
                            RecordBestCollision(other, self, imp2, cp, cp[0x33]);
                            f32 dvx = other->m_vecFrictionMoveSpeed.x - self->m_vecFrictionMoveSpeed.x;
                            f32 dvy = other->m_vecFrictionMoveSpeed.y - self->m_vecFrictionMoveSpeed.y;
                            f32 dvz = other->m_vecFrictionMoveSpeed.z - self->m_vecFrictionMoveSpeed.z;
                            f32 dwx = other->m_vecTurnSpeed.x - self->m_vecTurnSpeed.x;
                            f32 dwy = other->m_vecTurnSpeed.y - self->m_vecTurnSpeed.y;
                            f32 dwz = other->m_vecTurnSpeed.z - self->m_vecTurnSpeed.z;
                            f32 dvSq = dvx * dvx + dvy * dvy + dvz * dvz;
                            f32 dwSq = dwx * dwx + dwy * dwy + dwz * dwz;
                            FUN_002fa7e0(imp1, (dvSq < dwSq) ? dwSq : dvSq, (void*)0x00520D60, self, other, cp[0x30], cp[0x32]);
                            f32 fric = FUN_0036c4f8(cp);
                            if (FUN_0034ec18(fric / (f32)numCols, self, other, (f32*)cp) != 0) {
                                *(u64*)((u8*)self + 0x48) = (PhysEntFlags(self) & ~0x1000ULL) | 0x1000ULL;
                                *(u64*)((u8*)other + 0x48) = (PhysEntFlags(other) & ~0x1000ULL) | 0x1000ULL;
                            }
                        }
                    }
                } else {
                    f32 imp1 = -1.0f, imp2 = -1.0f;
                    CVectorPad savedMove = other->m_vecMoveFriction;
                    CVectorPad savedTurn = other->m_vecTurnFriction;
                    *(u64*)((u8*)other + 0x48) &= ~0x1000ULL;
                    other->m_vecMoveFriction.x = other->m_vecMoveFriction.y = other->m_vecMoveFriction.z = 0.0f;
                    other->m_vecTurnFriction.x = other->m_vecTurnFriction.y = other->m_vecTurnFriction.z = 0.0f;
                    for (s32 i = 0; i < numCols; i++) {
                        u8* cp = colBase + i * 0x40;
                        if (FUN_0034b128(self, other, (f32*)cp, &imp1, &imp2) != 0) {
                            RecordBestCollision(self, other, imp1, cp, cp[0x31]);
                            RecordBestCollision(other, self, imp2, cp, cp[0x33]);
                            f32 dvx = other->m_vecFrictionMoveSpeed.x - self->m_vecFrictionMoveSpeed.x;
                            f32 dvy = other->m_vecFrictionMoveSpeed.y - self->m_vecFrictionMoveSpeed.y;
                            f32 dvz = other->m_vecFrictionMoveSpeed.z - self->m_vecFrictionMoveSpeed.z;
                            f32 dwx = other->m_vecTurnSpeed.x - self->m_vecTurnSpeed.x;
                            f32 dwy = other->m_vecTurnSpeed.y - self->m_vecTurnSpeed.y;
                            f32 dwz = other->m_vecTurnSpeed.z - self->m_vecTurnSpeed.z;
                            f32 dvSq = dvx * dvx + dvy * dvy + dvz * dvz;
                            f32 dwSq = dwx * dwx + dwy * dwy + dwz * dwz;
                            FUN_002fa7e0(imp1, (dvSq < dwSq) ? dwSq : dvSq, (void*)0x00520D60, self, other, cp[0x30], cp[0x32]);
                            f32 fric = FUN_0036c4f8(cp);
                            if (FUN_0034ec18(fric / (f32)numCols, self, other, (f32*)cp) != 0) {
                                *(u64*)((u8*)self + 0x48) = (PhysEntFlags(self) & ~0x1000ULL) | 0x1000ULL;
                                *(u64*)((u8*)other + 0x48) = (PhysEntFlags(other) & ~0x1000ULL) | 0x1000ULL;
                            }
                        }
                    }
                    if (((PhysEntFlags(other) >> 20) & 1) == 0) {
                        *(u64*)((u8*)other + 0x48) |= 0x1000ULL;
                        other->m_vecMoveFriction = savedMove;
                        other->m_vecTurnFriction = savedTurn;
                    }
                }
            } else {
                f32 imp1 = -1.0f, imp2 = -1.0f;
                for (s32 i = 0; i < numCols; i++) {
                    u8* cp = colBase + i * 0x40;
                    if (FUN_0034b128(self, other, (f32*)cp, &imp1, &imp2) != 0) {
                        RecordBestCollision(self, other, imp1, cp, cp[0x31]);
                        RecordBestCollision(other, self, imp2, cp, cp[0x33]);
                        f32 dvx = other->m_vecFrictionMoveSpeed.x - self->m_vecFrictionMoveSpeed.x;
                        f32 dvy = other->m_vecFrictionMoveSpeed.y - self->m_vecFrictionMoveSpeed.y;
                        f32 dvz = other->m_vecFrictionMoveSpeed.z - self->m_vecFrictionMoveSpeed.z;
                        f32 dwx = other->m_vecTurnSpeed.x - self->m_vecTurnSpeed.x;
                        f32 dwy = other->m_vecTurnSpeed.y - self->m_vecTurnSpeed.y;
                        f32 dwz = other->m_vecTurnSpeed.z - self->m_vecTurnSpeed.z;
                        f32 dvSq = dvx * dvx + dvy * dvy + dvz * dvz;
                        f32 dwSq = dwx * dwx + dwy * dwy + dwz * dwz;
                        FUN_002fa7e0(imp1, (dvSq < dwSq) ? dwSq : dvSq, (void*)0x00520D60, self, other, cp[0x30], cp[0x32]);
                    }
                }
            }
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034fd60);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003537e0(CPhysical* self, CPtrListDoubleLink* sectorLists) {
    CVector totalOffset;
    totalOffset.x = totalOffset.y = totalOffset.z = 0.0f;
    CPhysical* pushedVeh = NULL;
    s32 hit = 0;

    u8* colModel = *(u8**)(*(u8**)(D_00486518[self->m_nModelIndex]) + 0x14);
    f32 cx = *(f32*)(colModel + 0x0);
    f32 cy = *(f32*)(colModel + 0x4);
    f32 cz = *(f32*)(colModel + 0x8);
    CVector center;
    center.x = self->m_matrix.right.x * cx + self->m_matrix.up.x * cy + self->m_matrix.at.x * cz + self->m_matrix.pos.x;
    center.y = self->m_matrix.right.y * cx + self->m_matrix.up.y * cy + self->m_matrix.at.y * cz + self->m_matrix.pos.y;
    center.z = self->m_matrix.right.z * cx + self->m_matrix.up.z * cy + self->m_matrix.at.z * cz + self->m_matrix.pos.z;
    f32 radius = *(f32*)(colModel + 0xC);

    if ((PhysEntFlags(self) & 0xE) == 0xE) {
        return 0;
    }

    s32 listIdx = 10;
    CPtrListDoubleLink* curList = sectorLists;
    while (--listIdx != -1) {
        CPtrNodeDoubleLink* node = curList->m_pNode;
        curList++;
        while (node != NULL) {
            CPhysical* other = (CPhysical*)node->pItem;
            node = node->pPrev;
            u64 otherType = PhysEntFlags(other) & 0xE;
            bool allowInf = (otherType == 0xE || otherType == 2 ||
                             (otherType == 8 && (PhysFlags64(other) & 0x400000000ULL) != 0) ||
                             ((PhysEntFlags(self) & 0xE) == 6 && otherType == 8 && (PhysEntFlags(other) & 0x80000000800ULL) != 0 && ((*(u64*)((u8*)other + 0x1E0) >> 22) & 1) == 0));
            if (other == self || other->m_n54 == (s16)D_00486468 ||
                ((PhysEntFlags(other) >> 23) & 1) == 0 ||
                (((PhysEntFlags(self) >> 33) & 1) != 0 && !allowInf) ||
                FUN_003c4170(radius, other, &center) == 0) {
                continue;
            }

            bool skip = false;
            if (otherType != 2) {
                u16 mid = (u16)self->m_nModelIndex;
                if ((mid == *(u16*)(D_0048A040 + 2) || mid == *(u16*)(D_0048A040 + 10) ||
                     mid == *(u16*)(D_0048A040 + 0xC) || mid == *(u16*)(D_0048A040 + 0xE) ||
                     mid == *(u16*)(D_0048A040 + 0x10)) &&
                    (otherType == 4 || otherType == 6) && self->m_matrix.at.z < 0.66f) {
                    skip = true;
                } else {
                    u16 omid = (u16)other->m_nModelIndex;
                    if ((omid == *(u16*)(D_0048A040 + 2) || omid == *(u16*)(D_0048A040 + 10) ||
                         omid == *(u16*)(D_0048A040 + 0xC) || omid == *(u16*)(D_0048A040 + 0xE) ||
                         omid == *(u16*)(D_0048A040 + 0x10)) &&
                        ((PhysEntFlags(self) & 0xE) == 4 || (PhysEntFlags(self) & 0xE) == 6) && other->m_matrix.at.z < 0.66f) {
                        skip = true;
                    } else if ((PhysEntFlags(self) & 0xE) == 8 && otherType == 4) {
                        if (*((u8*)self + 0x1DC) == 3 || ((*(u64*)((u8*)self + 0x1E0) >> 22) & 1) != 0) {
                            if (*(CPhysical**)((u8*)self + 0x1BC) == other) skip = true;
                        } else if ((PhysEntFlags(self) & 0x80000000800ULL) != 0) {
                            if (*(CPhysical**)((u8*)self + 0x1BC) == other) *(CPhysical**)((u8*)self + 0x1BC) = NULL;
                            skip = true;
                        }
                    } else if ((PhysEntFlags(self) & 0xE) == 4 && otherType == 8) {
                        if (*((u8*)other + 0x1DC) == 3 || ((*(u64*)((u8*)other + 0x1E0) >> 22) & 1) != 0) {
                            if (*(CPhysical**)((u8*)other + 0x1BC) == self) skip = true;
                        } else if ((otherType == 8) && (PhysEntFlags(other) & 0x80000000800ULL) != 0) {
                            if (*(CPhysical**)((u8*)other + 0x1BC) == self) *(CPhysical**)((u8*)other + 0x1BC) = NULL;
                            skip = true;
                        }
                    } else if ((self->m_nModelIndex == 0x13C || self->m_nModelIndex == 0x13D) && otherType == 6) {
                        skip = true;
                    } else if ((PhysEntFlags(self) & 0xE) == 6 && (other->m_nModelIndex == 0x13C || other->m_nModelIndex == 0x13D || *(CPhysical**)((u8*)self + 0x854) == other)) {
                        skip = true;
                    } else if (otherType == 6 && *(CPhysical**)((u8*)other + 0x854) == self) {
                        skip = true;
                    }
                }
            }

            if (skip) {
                continue;
            }

            other->m_n54 = (s16)D_00486468;
            u8 colBuf[0x810];
            typedef s32 (*ColFn)(CPhysical*, CPhysical*, void*);
            s32 numCols = ((ColFn)((void**)self->m_vtable)[0x6C / 4])(self, other, colBuf);
            if (numCols <= 0) {
                continue;
            }

            u16 bestIdx = 0;
            for (u16 i = 1; i < (u16)numCols; i++) {
                if (*(f32*)(colBuf + 0x10 + i * 0x40) > *(f32*)(colBuf + 0x10 + bestIdx * 0x40)) {
                    bestIdx = i;
                }
            }

            f32 scale = (D_004CD2D5 == 0) ? 1.2f : 1.5f;
            f32 invN = 1.0f / (f32)numCols;
            for (u16 i = 0; i < (u16)numCols; i++) {
                u8* cp = colBuf + i * 0x40;
                f32 depth = *(f32*)(cp + 0x10);
                totalOffset.x += invN * (depth * *(f32*)(cp + 0x20) * scale);
                totalOffset.y += invN * (depth * *(f32*)(cp + 0x24) * scale);
                totalOffset.z += invN * (depth * *(f32*)(cp + 0x28) * scale);
            }

            u64 selfType = PhysEntFlags(self) & 0xE;
            u8* bestCp = colBuf + bestIdx * 0x40;
            f32 bestDepth = *(f32*)(bestCp + 0x10);
            if (selfType == 4 && otherType == 4) {
                f32 dx = self->m_matrix.pos.x - other->m_matrix.pos.x;
                f32 dy = self->m_matrix.pos.y - other->m_matrix.pos.y;
                f32 dz = self->m_matrix.pos.z - other->m_matrix.pos.z;
                f32 dSq = dx * dx + dy * dy + dz * dz;
                if (dSq > 0.0f) {
                    f32 invD = 1.0f / PhysSqrt(dSq);
                    dx *= invD; dy *= invD; dz *= invD;
                } else {
                    dx = 1.0f;
                }
                totalOffset.x += bestDepth * dx * 0.5f;
                totalOffset.y += bestDepth * dy * 0.5f;
                totalOffset.z += bestDepth * dz * 0.5f;
            } else if (selfType == 6 && otherType == 4 && (*(s32*)((u8*)other + 0x354) == 1 || *(s32*)((u8*)other + 0x354) == 2)) {
                f32 nx = *(f32*)(bestCp + 0x20);
                f32 ny = *(f32*)(bestCp + 0x24);
                f32 nzAbs = PhysFabs(*(f32*)(bestCp + 0x28));
                f32 nSq = nx * nx + ny * ny;
                if (nSq > 0.0f) {
                    f32 invN2 = 1.0f / PhysSqrt(nSq);
                    nx *= invN2; ny *= invN2;
                } else {
                    nx = 1.0f;
                }
                if (nzAbs > 0.9f) nzAbs = 0.9f;
                f32 mult = 1.0f / (1.0f - nzAbs);
                totalOffset.x += mult * (bestDepth * nx);
                totalOffset.y += mult * (bestDepth * ny);
                pushedVeh = other;
            } else if (otherType == 6 && selfType == 4 && (*(s32*)((u8*)self + 0x354) == 1 || *(s32*)((u8*)self + 0x354) == 2)) {
                f32 nx = -*(f32*)(bestCp + 0x20);
                f32 ny = -*(f32*)(bestCp + 0x24);
                f32 nzAbs = PhysFabs(*(f32*)(bestCp + 0x28));
                f32 nSq = nx * nx + ny * ny;
                if (nSq > 0.0f) {
                    f32 invN2 = 1.0f / PhysSqrt(nSq);
                    nx *= invN2; ny *= invN2;
                } else {
                    nx = 1.0f;
                }
                if (nzAbs > 0.9f) nzAbs = 0.9f;
                f32 mult = 1.0f / (1.0f - nzAbs);
                FUN_00472688(other->m_matrix.pos.x + mult * (bestDepth * nx),
                             other->m_matrix.pos.y + mult * (bestDepth * ny),
                             other->m_matrix.pos.z, other);
                if ((PhysEntFlags(other) & 0xE) == 4) {
                    ((ColFn)((void**)other->m_vtable)[0x6C / 4])(other, self, colBuf);
                }
            } else {
                f32 mult = (D_004CD2D5 == 0) ? 0.2f : 0.4f;
                totalOffset.x += bestDepth * *(f32*)(bestCp + 0x20) * mult;
                totalOffset.y += bestDepth * *(f32*)(bestCp + 0x24) * mult;
                totalOffset.z += bestDepth * *(f32*)(bestCp + 0x28) * mult;
            }
            hit = 1;
        }
    }

    if (hit != 0) {
        FUN_00472688(self->m_matrix.pos.x + totalOffset.x,
                     self->m_matrix.pos.y + totalOffset.y,
                     self->m_matrix.pos.z + totalOffset.z, self);
        if (pushedVeh != NULL) {
            u8 colBuf[0x810];
            typedef s32 (*ColFn)(CPhysical*, CPhysical*, void*);
            ((ColFn)((void**)self->m_vtable)[0x6C / 4])(self, pushedVeh, colBuf);
        }
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_003537e0);
#endif

static inline void ProcessShiftPair(CPhysical* self, CPhysical* other, s32 numCols, bool applyFriction) {
    u8* colBase = D_006F3390;
    f32 imp1 = -1.0f;
    f32 imp2 = -1.0f;
    for (s32 i = 0; i < numCols; i++) {
        u8* cp = colBase + i * 0x40;
        if (FUN_0034b128(self, other, (f32*)cp, &imp1, &imp2) != 0) {
            CVectorPad colVec = *(CVectorPad*)(cp + 0x20);
            if (*(f32*)((u8*)self + 0x10C) < imp1) {
                *(CEntity**)((u8*)self + 0x150) = other;
                *(u16*)((u8*)self + 0x132) = (u16)cp[0x31];
                *(f32*)((u8*)self + 0x10C) = imp1;
                FUN_0036d480(other, (u8*)self + 0x150);
                *(CVectorPad*)((u8*)self + 0x120) = colVec;
            }
            if (*(f32*)((u8*)other + 0x10C) < imp2) {
                *(CEntity**)((u8*)other + 0x150) = self;
                *(f32*)((u8*)other + 0x10C) = imp2;
                *(u16*)((u8*)other + 0x132) = (u16)cp[0x33];
                FUN_0036d480(self, (u8*)other + 0x150);
                *(CVectorPad*)((u8*)other + 0x120) = colVec;
            }
            f32 dvx = other->m_vecFrictionMoveSpeed.x - self->m_vecFrictionMoveSpeed.x;
            f32 dvy = other->m_vecFrictionMoveSpeed.y - self->m_vecFrictionMoveSpeed.y;
            f32 dvz = other->m_vecFrictionMoveSpeed.z - self->m_vecFrictionMoveSpeed.z;
            f32 dwx = other->m_vecTurnSpeed.x - self->m_vecTurnSpeed.x;
            f32 dwy = other->m_vecTurnSpeed.y - self->m_vecTurnSpeed.y;
            f32 dwz = other->m_vecTurnSpeed.z - self->m_vecTurnSpeed.z;
            f32 dvSq = dvx * dvx + dvy * dvy + dvz * dvz;
            f32 dwSq = dwx * dwx + dwy * dwy + dwz * dwz;
            f32 maxSq = (dvSq < dwSq) ? dwSq : dvSq;
            FUN_002fa7e0(imp1, maxSq, (void*)0x00520D60, self, other, cp[0x30], cp[0x32]);
            if (applyFriction) {
                f32 fric = FUN_0036c4f8(cp);
                if (FUN_0034ec18(fric / (f32)numCols, self, other, (f32*)cp) != 0) {
                    *(u64*)((u8*)self + 0x48) = (PhysEntFlags(self) & ~0x1000ULL) | 0x1000ULL;
                    *(u64*)((u8*)other + 0x48) = (PhysEntFlags(other) & ~0x1000ULL) | 0x1000ULL;
                }
            }
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_00354dd8(CPhysical* self, u8* sector) {
    if (D_006F3B90 == 0) {
        D_006F3B90 = 1;
    }
    if (((PhysEntFlags(self) >> 23) & 1) == 0) {
        return 0;
    }

    u8* colModel = *(u8**)(*(u8**)(D_00486518[self->m_nModelIndex]) + 0x14);
    f32 cx = *(f32*)(colModel + 0x0);
    f32 cy = *(f32*)(colModel + 0x4);
    f32 cz = *(f32*)(colModel + 0x8);
    CVector center;
    center.x = self->m_matrix.right.x * cx + self->m_matrix.up.x * cy + self->m_matrix.at.x * cz + self->m_matrix.pos.x;
    center.y = self->m_matrix.right.y * cx + self->m_matrix.up.y * cy + self->m_matrix.at.y * cz + self->m_matrix.pos.y;
    center.z = self->m_matrix.right.z * cx + self->m_matrix.up.z * cy + self->m_matrix.at.z * cz + self->m_matrix.pos.z;
    f32 radius = *(f32*)(colModel + 0xC);

    static const u32 offsets[4] = { 0x1C, 0x20, 0x0C, 0x10 };
    for (s32 listIdx = 3; listIdx >= 0; listIdx--) {
        CPtrNodeDoubleLink* node = *(CPtrNodeDoubleLink**)(sector + offsets[listIdx]);
        while (node != NULL) {
            CPhysical* other = (CPhysical*)node->pItem;
            node = node->pPrev;
            bool skip = ((PhysEntFlags(other) & 0xE) == 8 && ((*(u64*)((u8*)other + 0x1E0) >> 25) & 1) != 0 && other->m_matrix.at.z < 0.66f);
            if (other != self && !skip && other->m_n54 != (s16)D_00486468 &&
                ((PhysEntFlags(other) >> 23) & 1) != 0 && FUN_003c4170(radius, other, &center) != 0) {
                other->m_n54 = (s16)D_00486468;
                typedef s32 (*ColFn)(CPhysical*, CPhysical*, void*);
                ((ColFn)((void**)self->m_vtable)[0x6C / 4])(self, other, D_006F3390);
                s32 numCols = ((ColFn)((void**)self->m_vtable)[0x6C / 4])(self, other, D_006F3390);
                if (numCols > 0) {
                    bool inf1 = ((PhysEntFlags(self) >> 20) & 1) != 0;
                    bool inf2 = ((PhysEntFlags(other) >> 20) & 1) != 0;
                    if (!inf1 && !inf2) {
                        ProcessShiftPair(self, other, numCols, true);
                    } else if (!inf1 && inf2) {
                        CVectorPad savedMove = other->m_vecMoveFriction;
                        CVectorPad savedTurn = other->m_vecTurnFriction;
                        *(u64*)((u8*)other + 0x48) &= ~0x1000ULL;
                        other->m_vecMoveFriction.x = other->m_vecMoveFriction.y = other->m_vecMoveFriction.z = 0.0f;
                        other->m_vecTurnFriction.x = other->m_vecTurnFriction.y = other->m_vecTurnFriction.z = 0.0f;
                        ProcessShiftPair(self, other, numCols, true);
                        if (((PhysEntFlags(other) >> 20) & 1) == 0) {
                            *(u64*)((u8*)other + 0x48) |= 0x1000ULL;
                            other->m_vecMoveFriction = savedMove;
                            other->m_vecTurnFriction = savedTurn;
                        }
                    } else if (inf1 && !inf2) {
                        CVectorPad savedMove = self->m_vecMoveFriction;
                        CVectorPad savedTurn = self->m_vecTurnFriction;
                        *(u64*)((u8*)self + 0x48) &= ~0x1000ULL;
                        self->m_vecMoveFriction.x = self->m_vecMoveFriction.y = self->m_vecMoveFriction.z = 0.0f;
                        self->m_vecTurnFriction.x = self->m_vecTurnFriction.y = self->m_vecTurnFriction.z = 0.0f;
                        ProcessShiftPair(self, other, numCols, true);
                        if (((PhysEntFlags(self) >> 20) & 1) == 0) {
                            *(u64*)((u8*)self + 0x48) |= 0x1000ULL;
                            self->m_vecMoveFriction = savedMove;
                            self->m_vecTurnFriction = savedTurn;
                        }
                    } else {
                        ProcessShiftPair(self, other, numCols, false);
                    }
                    if (((PhysEntFlags(other) >> 4) & 0x1F) == 2) {
                        *(u64*)((u8*)other + 0x48) = (PhysEntFlags(other) & ~0x1F0ULL) | 0x30ULL;
                        if ((PhysEntFlags(other) & 0xE) == 4) {
                            FUN_0043b558(other);
                        }
                        return 1;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_00354dd8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_00355d28(CPhysical* self, CEntity* other, void* colPoint) {
    s32 res = FUN_003c3f58(self, other);
    if (res == 0) {
        return 0;
    }
    void* col1 = *(void**)(*(u8**)(D_00486518[self->m_nModelIndex]) + 0x14);
    void* col2 = *(void**)(*(u8**)(D_00486518[other->m_nModelIndex]) + 0x14);
    res = FUN_002b8ed0(self, col1, other, col2, colPoint, 0, 0);
    if (res > 0) {
        FUN_0034a930(self, other);
        if ((PhysEntFlags(other) & 0xE) != 2) {
            FUN_0034a930(other, self);
        }
        if ((PhysEntFlags(other) & 0xE) == 2 || (PhysEntFlags(other) & 0x80000000800ULL) != 0) {
            *(u64*)((u8*)self + 0x48) = (PhysEntFlags(self) & ~0x200000000ULL) | 0x200000000ULL;
        }
    }
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_00355d28);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00355e68(CPhysical* self, CEntity* ent) {
    s16 i = 0;
    while (i < (s32)*((u8*)self + 0x136)) {
        if (self->m_aCollisionRecords[i] == ent) {
            for (s16 j = i; j < (s32)*((u8*)self + 0x136) - 1; j++) {
                self->m_aCollisionRecords[j] = self->m_aCollisionRecords[j + 1];
            }
            (*((u8*)self + 0x136))--;
        } else {
            i++;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_00355e68);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00355f10(CPhysical* self, CPhysical* other, const CVector* offset) {
    f32 ox = offset->x;
    f32 oy = offset->y;
    f32 oz = offset->z;
    f32 dt = D_004CD110 * 0.9f;
    f32 px = self->m_matrix.right.x * ox + self->m_matrix.up.x * oy + self->m_matrix.at.x * oz + self->m_matrix.pos.x + dt * self->m_vecFrictionMoveSpeed.x;
    f32 py = self->m_matrix.right.y * ox + self->m_matrix.up.y * oy + self->m_matrix.at.y * oz + self->m_matrix.pos.y + dt * self->m_vecFrictionMoveSpeed.y;
    f32 pz = self->m_matrix.right.z * ox + self->m_matrix.up.z * oy + self->m_matrix.at.z * oz + self->m_matrix.pos.z + dt * self->m_vecFrictionMoveSpeed.z;

    FUN_0018fa50(other, 2);
    other->m_matrix = self->m_matrix;
    if (other->m_pMatrix != NULL) {
        f32* rw = (f32*)other->m_pMatrix;
        rw[0] = other->m_matrix.right.x; rw[1] = other->m_matrix.right.y; rw[2] = other->m_matrix.right.z;
        rw[4] = other->m_matrix.up.x;    rw[5] = other->m_matrix.up.y;    rw[6] = other->m_matrix.up.z;
        rw[8] = other->m_matrix.at.x;    rw[9] = other->m_matrix.at.y;    rw[10] = other->m_matrix.at.z;
        rw[12] = other->m_matrix.pos.x;  rw[13] = other->m_matrix.pos.y;  rw[14] = other->m_matrix.pos.z;
    }
    FUN_00472688(px, py, pz, other);
    FUN_003562c0(other, (const CVectorPad*)((u8*)self + 0x140));
    if (other->m_pMatrix != NULL) {
        f32* rw = (f32*)other->m_pMatrix;
        rw[0] = other->m_matrix.right.x; rw[1] = other->m_matrix.right.y; rw[2] = other->m_matrix.right.z;
        rw[4] = other->m_matrix.up.x;    rw[5] = other->m_matrix.up.y;    rw[6] = other->m_matrix.up.z;
        rw[8] = other->m_matrix.at.x;    rw[9] = other->m_matrix.at.y;    rw[10] = other->m_matrix.at.z;
        rw[12] = other->m_matrix.pos.x;  rw[13] = other->m_matrix.pos.y;  rw[14] = other->m_matrix.pos.z;
    }
    FUN_003c3208(other);
    FUN_0018f8f8(other);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_00355f10);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003561c0(const CVectorPad* vectors, const CVector* dir) {
    const CVectorPad* v0 = &vectors[0];
    const CVectorPad* v1 = &vectors[1];
    CVector sum;
    sum.x = v1->x + v0->x;
    sum.y = v1->y + v0->y;
    sum.z = v1->z + v0->z;

    CVector diff;
    diff.x = v1->x - v0->x;
    diff.y = v1->y - v0->y;
    diff.z = v1->z - v0->z;

    f32 dotDiff = dir->x * diff.x + dir->y * diff.y + dir->z * diff.z;
    s32 res;
    if (0.0f < dir->x * sum.x + dir->y * sum.y + dir->z * sum.z) {
        res = 3;
        if (0.0f < dotDiff) {
            res = 0;
        }
    } else {
        res = 2;
        if (0.0f < dotDiff) {
            res = 1;
        }
    }
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_003561c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00356288(f32 x, f32 y, f32 z, CPhysical* self) {
    CVectorPad v;
    v.x = x;
    v.y = y;
    v.z = z;
    f32* dst = (f32*)((u8*)self + 0x140);
    dst[0] = v.x;
    dst[1] = v.y;
    dst[2] = v.z;
    dst[3] = v.pad;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_00356288);
#endif

void FUN_003562c0(CPhysical* self, const CVectorPad* v) {
    f32* dst = (f32*)((u8*)self + 0x140);
    dst[0] = v->x;
    dst[1] = v->y;
    dst[2] = v->z;
    dst[3] = v->pad;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003562e8(CPhysical* self) {
    if (FUN_0010d438(self) == 0) {
        if (((*(u64*)((u8*)self + 0x48) >> 52) & 1) == 0) {
            *(u64*)((u8*)self + 0xE8) |= 0x4000000000000000ULL;
            *(u64*)((u8*)self + 0x48) = (*(u64*)((u8*)self + 0x48) & ~0x0010000000000000ULL) | 0x0010000000000000ULL;
        }
    } else {
        if (((*(u64*)((u8*)self + 0x48) >> 52) & 1) != 0) {
            *(u64*)((u8*)self + 0x48) &= ~0x0010000000000000ULL;
            *(u64*)((u8*)self + 0xE8) &= ~0x4000000000000000ULL;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_003562e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003563d0(CPhysical* self) {
    if (((*((u8*)self + 0x154) >> 2) & 1) == 0) {
        u64 flags = *(u64*)((u8*)self + 0xE8);
        if ((flags & 0x10000000000ULL) == 0) {
            if ((flags & 0xC080000000000000ULL) == 0) {
                return FUN_003c51c0(self);
            }
        }
    } else {
        FUN_003562e8(self);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_003563d0);
#endif

s32 func_00356440(void) {
    return 0;
}

}
