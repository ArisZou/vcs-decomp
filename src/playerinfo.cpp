#include "common.h"
#include "CVector.h"
#include "CPtrList.h"
#include "CPlayerInfo.h"

extern "C" {

extern u32 D_004CD104;
extern f32 D_004CD110;
extern u8 D_004CD124;
extern u8 D_004CD128;
extern u32 D_004CD16C;
extern u32 D_004CD358;
extern s32 D_004CD360;
extern f32 D_004CD364;
extern s32 D_004CD368;
extern f32 D_004CD36C;
extern s32 D_004CD370;
extern f32 D_004CD374;
extern f32 D_004CD378;
extern f32 D_004CD37C;
extern f32 D_004CD380;
extern f32 D_004CD384;
extern f32 D_004CD388;
extern f32 D_004CD38C;
extern f32 D_004CD390;
extern s32 D_004CD394;
extern s32 D_004CD398;
extern u16 D_00486468;
extern u32* D_00486518;
extern u32 D_004873F8;
extern u32 D_004873FC;
extern u32 D_00487490;
extern u32 D_00489F7C;
extern u8* D_0048A2A0;
extern s32 D_0048A9A4;
extern u8* D_0048F374;
extern u8 D_004ADE18[];
extern u8 D_004ADE20[];
extern u8 D_004E4910[];
extern f32 D_0050BFD0;
extern f32 D_0050BFD4;
extern f32 D_0050BFD8;
extern u32 D_0050BFDC;
extern s32 D_0050BFE0;
extern u8 D_0051D7D0[];
extern u8 D_006F44D0[];

void FUN_00181b78(void);
s32 FUN_001908c0(void*, void*, void*, void*, s32, s32, s32, s32);
void FUN_001943b8(void);
void FUN_00198c78(s32);
void FUN_00198d20(f32, void*);
void FUN_00199a20(void);
u16 FUN_00214ac0(void*);
void FUN_00219cb8(void*, s32);
s32 FUN_00219d50(void*);
void FUN_00238038(void*);
s32 FUN_00247258(void*);
s32 FUN_00261280(void*);
s32 FUN_00268880(f32, u32, void*, s32, s32, s32, s32, s32, s32);
void FUN_002749b8(void*);
void FUN_00285230(void);
u8* FUN_002852a8(s32);
s32 FUN_002860b0(void*);
s32 FUN_00286100(void*);
void FUN_002a9e20(void);
void* FUN_002bd148(s32);
void FUN_002be9f8(f32, void*, void*);
void FUN_002e3448(f32, void*);
void FUN_002f4960(void);
void FUN_002f4d30(void);
void FUN_003017e0(void*, void*, s16, s32);
void FUN_003021c0(void);
void FUN_00302430(void*);
s32 FUN_00303f38(void*, void*, void*);
s32 FUN_00304438(void*, void*, void*);
void FUN_0030a700(void*);
s32 FUN_0030c984(f32);
void FUN_00318f20(void);
s16* FUN_0031da80(void*, s32);
void FUN_003606c8(void);
f32 FUN_00369178(f32);
void FUN_00376d90(f32, void*, s32);
void FUN_00378dd8(void*);
void FUN_0037c0e8(void*);
void FUN_0037c3f8(void*, s32, s32, s32);
void* FUN_0038e9f8(void*, void*, void*);
void FUN_003af508(void*, s32, s32);
void FUN_003bb670(void*, s32, ...);
void FUN_003cba50(s32);
void FUN_003bc778(void);
s32 FUN_003e6938(void*);
s32 FUN_003e9930(void*, ...);
s32 FUN_003f3968(void*, s32);
s32 FUN_003f39f0(void);
void FUN_003f4828(void*, s32);
void* FUN_003fb1a8(void*, void*);
void* FUN_003fb340(void*);
s32 FUN_0040d420(void);
s32 FUN_0040d438(void);
f32 FUN_0044a648(f32, f32);
void FUN_00470cf8(void);
u8* FUN_0047eee8(void*);

void* FUN_0024a2d0(void);
void* FUN_0024a430(void);
CVectorPad FUN_0024a0d8(u8** p);
CVectorPad FUN_0024a150(void);
void FUN_0024a8c0(u8** p, s32 veh);
void FUN_00248d48(CPlayerInfo* p, u8* veh);

static inline f32 SqrtF(f32 x) {
    f32 r;
    __asm__("sqrt.s\t%0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline u8* GetEntityPtr78(u8* ent) {
    if (*(u8**)(ent + 0x78) == NULL) {
        u32 arg;
        u8 tmp;
        __builtin_memcpy(&arg, ent + 0x0A, 4);
        *(void**)(ent + 0x78) = FUN_0038e9f8(ent, &arg, &tmp);
        *(u8*)(ent + 4) = tmp;
    }
    return *(u8**)(ent + 0x78);
}

void FUN_002472b0(u32* p) {
    u8* remote = (u8*)p[0x1C];
    p[0] = 0;
    p[1] = 0;
    if (remote != NULL) {
        *(u64*)(remote + 0x260) &= ~0x8000000000000000ULL;
        p[0x1C] = 0;
    }
    p[0x30] = 0;
    *(f32*)(p + 0x52) = 1.0f;
    p[0x2F] = 0;
    *(u8*)(p + 0x38) = 0;
    p[0x39] = 0;
    *(u8*)(p + 0x57) = 0;
    *(u16*)(p + 0x51) = 0;
    p[0x3A] = 0;
    p[0x3B] = 0;
    p[0x3C] = 0;
    *(u8*)(p + 0x33) = 0;
    p[0x32] = 0;
    p[0x3E] = 0;
    p[0x3F] = 0;
    p[0x34] = 0;
    p[0x35] = 0;
    p[0x36] = 0;
    p[0x37] = 0;
    p[0x40] = 0;
    p[0x42] = 0;
    p[0x41] = 0;
    p[0x43] = 0;
    p[0x44] = 0;
    p[0x45] = 0;
    p[0x46] = 0;
    p[0x47] = 0;
    p[0x48] = 0;
    p[0x49] = 0;
    p[0x4A] = 0;
    p[0x4B] = 0;
    p[0x4C] = 0;
    p[0x4D] = 0;
    p[0x4E] = 0;
    p[0x4F] = 0;
    p[0x60] = 1;
    *(u16*)((u8*)p + 0x186) = 0x14;
    p[0x58] = 0;
    p[0x50] = 0;
    p[0x5A] = 0;
    p[0x5B] = 0;
    p[0x5C] = 0;
    ((u8*)p)[0x175] = 100;
    p[0x59] = 0;
    p[0x5E] = 0;
    p[0x5F] = 0;
    p[0x53] = 0;
    p[0x54] = 0;
    p[0x55] = 0;
    p[0x56] = 0;
    *(u8*)(p + 0x61) = 0;
    ((u8*)p)[0x174] = 100;
}


#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CPlayerInfo::Process(void) {
    u8* ped = (u8*)m_pPed;
    bool startTaxiTimer = true;
    if (m_bUnusedTaxiThing != 0 && FUN_00219d50(ped) != 0) {
        u8* veh = *(u8**)(ped + 0x480);
        s16 model = *(s16*)(veh + 0x56);
        if ((model == 0xE2 || model == 0xB7 || model == -0x3BF) &&
            *(u8**)(veh + 0x384) == ped && FUN_003f39f0() > 0) {
            u32 timePassed = D_004CD104 - m_nUnusedTaxiTimer;
            while (timePassed >= 1000) {
                timePassed -= 1000;
                m_nUnusedTaxiTimer += 1000;
                m_nMoney++;
            }
            startTaxiTimer = false;
        }
    }
    if (startTaxiTimer) {
        m_nUnusedTaxiTimer = D_004CD104;
    }

    if (FUN_00219d50(ped) == 0 || *(u8**)(ped + 0x480) == NULL) {
        m_nTimeCarSpentOnTwoWheels = 0;
        m_nTimeNotFullyOnGround = 0;
        m_nTimeSpentOnWheelie = 0;
        m_nTimeSpentOnStoppie = 0;
        m_nCancelWheelStuntTimer = 0;
    } else {
        u8* veh = *(u8**)(ped + 0x480);
        s32 vehType = *(s32*)(veh + 0x354);
        if (vehType == 0) {
            if (*(u8*)(veh + 0x7FC) < 3) {
                m_nTimeNotFullyOnGround += FUN_0030c984(D_004CD110 * 20.0f);
            } else {
                m_nTimeNotFullyOnGround = 0;
            }
            if (*(f32*)(veh + 0x688) == 1.0f && *(f32*)(veh + 0x68C) == 1.0f) {
                if (*(f32*)(veh + 0x680) < 1.0f && *(f32*)(veh + 0x684) < 1.0f && *(f32*)(veh + 0x10C) == 0.0f) {
                    m_nTimeCarSpentOnTwoWheels += FUN_0030c984(D_004CD110 * 20.0f);
                    m_nDistanceCarTravelledOnTwoWheels += *(f32*)(veh + 0x108);
                    f32 t = (f32)m_nCancelWheelStuntTimer - (f32)FUN_0030c984(D_004CD110 * 20.0f) * 0.5f;
                    m_nCancelWheelStuntTimer = FUN_0030c984(t > 0.0f ? t : 0.0f);
                } else if (m_nTimeCarSpentOnTwoWheels != 0 && m_nCancelWheelStuntTimer < 500) {
                    m_nCancelWheelStuntTimer += FUN_0030c984(D_004CD110 * 20.0f);
                } else {
                    if (m_nTimeCarSpentOnTwoWheels >= 2000) {
                        m_nLastTimeCarSpentOnTwoWheels = m_nTimeCarSpentOnTwoWheels;
                        m_nLastDistanceCarTravelledOnTwoWheels = m_nDistanceCarTravelledOnTwoWheels;
                        if (D_004CD360 < m_nTimeCarSpentOnTwoWheels / 1000) {
                            D_004CD360 = m_nTimeCarSpentOnTwoWheels / 1000;
                        }
                        if (D_004CD364 < m_nDistanceCarTravelledOnTwoWheels) {
                            D_004CD364 = m_nDistanceCarTravelledOnTwoWheels;
                        }
                    }
                    m_nTimeCarSpentOnTwoWheels = 0;
                    m_nDistanceCarTravelledOnTwoWheels = 0.0f;
                    m_nCancelWheelStuntTimer = 0;
                }
            } else if (*(f32*)(veh + 0x680) == 1.0f && *(f32*)(veh + 0x684) == 1.0f) {
                if (m_nTimeCarSpentOnTwoWheels != 0 && m_nCancelWheelStuntTimer < 500) {
                    m_nCancelWheelStuntTimer += FUN_0030c984(D_004CD110 * 20.0f);
                } else {
                    if (m_nTimeCarSpentOnTwoWheels >= 2000) {
                        m_nLastTimeCarSpentOnTwoWheels = m_nTimeCarSpentOnTwoWheels;
                        m_nLastDistanceCarTravelledOnTwoWheels = m_nDistanceCarTravelledOnTwoWheels;
                        if (D_004CD360 < m_nTimeCarSpentOnTwoWheels / 1000) {
                            D_004CD360 = m_nTimeCarSpentOnTwoWheels / 1000;
                        }
                        if (D_004CD364 < m_nDistanceCarTravelledOnTwoWheels) {
                            D_004CD364 = m_nDistanceCarTravelledOnTwoWheels;
                        }
                    }
                    m_nTimeCarSpentOnTwoWheels = 0;
                    m_nDistanceCarTravelledOnTwoWheels = 0.0f;
                    m_nCancelWheelStuntTimer = 0;
                }
            } else if (m_nTimeCarSpentOnTwoWheels != 0) {
                if (m_nTimeCarSpentOnTwoWheels >= 2000) {
                    m_nLastTimeCarSpentOnTwoWheels = m_nTimeCarSpentOnTwoWheels;
                    m_nLastDistanceCarTravelledOnTwoWheels = m_nDistanceCarTravelledOnTwoWheels;
                    if (D_004CD360 < m_nTimeCarSpentOnTwoWheels / 1000) {
                        D_004CD360 = m_nTimeCarSpentOnTwoWheels / 1000;
                    }
                    if (D_004CD364 < m_nDistanceCarTravelledOnTwoWheels) {
                        D_004CD364 = m_nDistanceCarTravelledOnTwoWheels;
                    }
                }
                m_nTimeCarSpentOnTwoWheels = 0;
                m_nDistanceCarTravelledOnTwoWheels = 0.0f;
                m_nCancelWheelStuntTimer = 0;
            }
            m_nTimeSpentOnWheelie = 0;
            m_nTimeSpentOnStoppie = 0;
        } else if (vehType == 6 || vehType == 8) {
            if (*(f32*)(veh + 0x550) == 1.0f && *(f32*)(veh + 0x554) == 1.0f) {
                if (*(f32*)(veh + 0x558) < 1.0f || (*(f32*)(veh + 0x55C) < 1.0f && *(f32*)(veh + 0x10C) == 0.0f)) {
                    m_nTimeSpentOnWheelie += FUN_0030c984(D_004CD110 * 20.0f);
                    m_nDistanceTravelledOnWheelie += *(f32*)(veh + 0x108);
                    f32 t = (f32)m_nCancelWheelStuntTimer - (f32)FUN_0030c984(D_004CD110 * 20.0f) * 0.2f;
                    m_nCancelWheelStuntTimer = FUN_0030c984(t > 0.0f ? t : 0.0f);
                } else if (m_nTimeSpentOnWheelie != 0 && m_nCancelWheelStuntTimer < 500) {
                    m_nCancelWheelStuntTimer += FUN_0030c984(D_004CD110 * 20.0f);
                } else {
                    if ((f32)m_nTimeSpentOnWheelie >= 3000.0f) {
                        m_nLastTimeSpentOnWheelie = m_nTimeSpentOnWheelie;
                        m_nLastDistanceTravelledOnWheelie = m_nDistanceTravelledOnWheelie;
                        if (D_004CD368 < m_nTimeSpentOnWheelie / 1000) {
                            D_004CD368 = m_nTimeSpentOnWheelie / 1000;
                        }
                        if (D_004CD36C < m_nDistanceTravelledOnWheelie) {
                            D_004CD36C = m_nDistanceTravelledOnWheelie;
                        }
                    }
                    m_nTimeSpentOnWheelie = 0;
                    m_nDistanceTravelledOnWheelie = 0.0f;
                    m_nCancelWheelStuntTimer = 0;
                }
            } else if (m_nTimeSpentOnWheelie != 0) {
                if ((f32)m_nTimeSpentOnWheelie >= 3000.0f) {
                    m_nLastTimeSpentOnWheelie = m_nTimeSpentOnWheelie;
                    m_nLastDistanceTravelledOnWheelie = m_nDistanceTravelledOnWheelie;
                    if (D_004CD368 < m_nTimeSpentOnWheelie / 1000) {
                        D_004CD368 = m_nTimeSpentOnWheelie / 1000;
                    }
                    if (D_004CD36C < m_nDistanceTravelledOnWheelie) {
                        D_004CD36C = m_nDistanceTravelledOnWheelie;
                    }
                }
                m_nTimeSpentOnWheelie = 0;
                m_nDistanceTravelledOnWheelie = 0.0f;
                m_nCancelWheelStuntTimer = 0;
            } else if (*(f32*)(veh + 0x558) == 1.0f && *(f32*)(veh + 0x55C) == 1.0f && *(f32*)(veh + 0x10C) == 0.0f) {
                m_nTimeSpentOnStoppie += FUN_0030c984(D_004CD110 * 20.0f);
                m_nDistanceTravelledOnStoppie += *(f32*)(veh + 0x108);
                f32 t = (f32)m_nCancelWheelStuntTimer - (f32)FUN_0030c984(D_004CD110 * 20.0f) * 0.2f;
                m_nCancelWheelStuntTimer = FUN_0030c984(t > 0.0f ? t : 0.0f);
            } else if (m_nTimeSpentOnStoppie != 0 && m_nCancelWheelStuntTimer < 500) {
                m_nCancelWheelStuntTimer += FUN_0030c984(D_004CD110 * 20.0f);
            } else {
                if (m_nTimeSpentOnStoppie >= 2000) {
                    m_nLastTimeSpentOnStoppie = m_nTimeSpentOnStoppie;
                    m_nLastDistanceTravelledOnStoppie = m_nDistanceTravelledOnStoppie;
                    if (D_004CD370 < m_nTimeSpentOnStoppie / 1000) {
                        D_004CD370 = m_nTimeSpentOnStoppie / 1000;
                    }
                    if (D_004CD374 < m_nDistanceTravelledOnStoppie) {
                        D_004CD374 = m_nDistanceTravelledOnStoppie;
                    }
                }
                m_nTimeSpentOnStoppie = 0;
                m_nDistanceTravelledOnStoppie = 0.0f;
                m_nCancelWheelStuntTimer = 0;
            }
            m_nTimeCarSpentOnTwoWheels = 0;
            m_nTimeNotFullyOnGround = 0;
        } else {
            m_nTimeCarSpentOnTwoWheels = 0;
            m_nTimeNotFullyOnGround = 0;
            m_nTimeSpentOnWheelie = 0;
            m_nTimeSpentOnStoppie = 0;
            m_nCancelWheelStuntTimer = 0;
        }
    }

    if (m_nVisibleMoney != m_nMoney) {
        s32 diff = m_nMoney - m_nVisibleMoney;
        s32 diffAbs = diff < 0 ? -diff : diff;
        s32 changeBy;
        if (diffAbs > 100000) {
            changeBy = 12345;
        } else if (diffAbs > 10000) {
            changeBy = 1234;
        } else if (diffAbs > 1000) {
            changeBy = 123;
        } else if (diffAbs > 50) {
            changeBy = 42;
        } else {
            changeBy = 1;
        }
        if (diff < 0) {
            m_nVisibleMoney -= changeBy;
        } else {
            m_nVisibleMoney += changeBy;
        }
    }

    f32 rd = (m_fRoadDensity - 1.0f) * 0.6f + 1.0f;
    if (rd < 0.5f) rd = 0.5f;
    if (rd > 1.45f) rd = 1.45f;
    m_fRoadDensity = rd;

    s32 enterOrExitVeh;
    if ((*(u64*)(ped + 0x1D0) & 0x400) != 0 && FUN_00219d50(ped) != 0) {
        enterOrExitVeh = FUN_00286100(FUN_002852a8(0));
    } else {
        enterOrExitVeh = FUN_002860b0(FUN_002852a8(0));
    }
    if (m_nCarCheckCounter != 0) {
        enterOrExitVeh = 1;
        m_nCarCheckCounter--;
    }

    s32 pedState = *(s32*)(ped + 0x8C4);
    if (enterOrExitVeh != 0 && pedState != 0x24 && pedState != 0x0C && pedState != 0x3C && pedState != 0x0D &&
        pedState != 0x3A && pedState != 0x39) {
        if (FUN_00219d50(ped) != 0 && (*(u64*)(*(u8**)(ped + 0x480) + 0x260) & 0x1000000000000000ULL) == 0) {
            if (m_pRemoteVehicle == NULL) {
                u8* veh = *(u8**)(ped + 0x480);
                if (*(s32*)(veh + 0x354) == 1 && *(s32*)(veh + 0x2A0) != 4) {
                    FUN_00302430(ped);
                    *(u64*)(ped + 0x1D0) |= 0x10ULL;
                } else {
                    u32 status = (u32)(*(u64*)(veh + 0x48) >> 4) & 0x1F;
                    if (status != 5 && status != 6 && *(s32*)(veh + 0x2A0) != 4) {
                        void* vt = *(void**)(veh + 0x5C);
                        typedef s32 (*CanJumpFn)(void*);
                        s32 canJump = ((CanJumpFn)(*(void**)((u8*)vt + 0xD0)))(veh);
                        u8* mi = FUN_0047eee8(veh);
                        f32* vel = (f32*)(veh + 0x140);
                        f32 speed = SqrtF(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
                        if ((*(u32*)(mi + 0x27C) & 0x40) != 0 && (canJump != 0 || speed < 0.4f)) {
                            FUN_003bb670(ped, 0x10, veh);
                        } else if ((*(s32*)(veh + 0x354) == 4 || *(s32*)(veh + 0x354) == 5) ? (canJump != 0) : (canJump != 0 || speed < 0.1f)) {
                            FUN_003bb670(ped, 0x10);
                        } else {
                            if (status != 0 && veh != (u8*)D_004CD358) {
                                *(u8*)(veh + 0x216) = 1;
                                *(u32*)(veh + 0x200) = D_004CD104 + 1000;
                            }
                        }
                    }
                }
            }
        } else {
            if (FUN_00286100(FUN_002852a8(0)) != 0 || m_nCarCheckCounter != 0) {
                s32 ps = *(s32*)(ped + 0x8C4);
                if (ps != 0x11 && ps != 0x10 && ps != 0x16) {
                    u8* carBelow = NULL;
                    s32 weAreOnBoat = 0;
                    f32 lastCloseness = 0.0f;
                    u8* surfaceBelow = *(u8**)(ped + 0x514);
                    if (surfaceBelow != NULL && (*(u64*)(surfaceBelow + 0x48) & 0xE) == 4 && (*(u64*)(surfaceBelow + 0x268) & 0x400) == 0) {
                        carBelow = surfaceBelow;
                        if ((*(s32*)(surfaceBelow + 0x354) == 1 || *(s32*)(surfaceBelow + 0x354) == 2) && *(s16*)(surfaceBelow + 0x56) != 0x116) {
                            weAreOnBoat = 1;
                            *(u64*)(ped + 0x1C8) |= 0x1000000000000000ULL;
                            if (((*(u64*)(surfaceBelow + 0x48) >> 4) & 0x1F) != 5 && *(f32*)(surfaceBelow + 0x28) > 0.3f) {
                                FUN_0030a700(ped);
                            }
                        }
                    }
                    if (weAreOnBoat == 0) {
                        f32 px = *(f32*)(ped + 0x30);
                        f32 py = *(f32*)(ped + 0x34);
                        f32 minX = px - 10.0f;
                        f32 maxX = px + 10.0f;
                        f32 minY = py - 10.0f;
                        f32 maxY = py + 10.0f;
                        s32 minXS = (s32)(minX * 0.0125f + 30.0f);
                        s32 maxXS = (s32)(maxX * 0.0125f + 30.0f);
                        s32 minYS = (s32)(minY * 0.0125f + 25.0f);
                        s32 maxYS = (s32)(maxY * 0.0125f + 25.0f);
                        if (minXS < 0) minXS = 0;
                        if (minXS > 0x31) minXS = 0x31;
                        if (minYS < 0) minYS = 0;
                        if (minYS > 0x31) minYS = 0x31;
                        if (maxXS < 0) maxXS = 0;
                        if (maxXS > 0x31) maxXS = 0x31;
                        if (maxYS < 0) maxYS = 0;
                        if (maxYS > 0x31) maxYS = 0x31;
                        if (D_00486468 < 0xFFFF) {
                            D_00486468++;
                        } else {
                            FUN_001943b8();
                            D_00486468 = 1;
                        }
                        for (s32 curY = minYS; curY <= maxYS; curY++) {
                            for (s32 curX = minXS; curX <= maxXS; curX++) {
                                u8* sector = (u8*)FUN_00472698(curX, curY);
                                FindClosestCarSectorList(*(CPtrList*)(sector + 0x1C), (CPed*)ped, minX, minY, maxX, maxY, &lastCloseness, (CVehicle**)&carBelow, 1);
                                FindClosestCarSectorList(*(CPtrList*)(sector + 0x20), (CPed*)ped, minX, minY, maxX, maxY, &lastCloseness, (CVehicle**)&carBelow, 1);
                                FindClosestCarSectorList(*(CPtrList*)(sector + 0x08), (CPed*)ped, minX, minY, maxX, maxY, &lastCloseness, (CVehicle**)&carBelow, 1);
                            }
                        }
                    }
                    if (carBelow != NULL && weAreOnBoat == 0) {
                        if ((*(u64*)(carBelow + 0x48) & 0xE) == 0xE) {
                            u8* ent = *(u8**)(carBelow + 0x160);
                            s32 ps2 = *(s32*)(ped + 0x8C4);
                            bool ok = (ps2 != 0x2D && ps2 != 0x10 && ps2 != 0x16 && *(s32*)(ped + 0x820) == 0);
                            u8* ptr = GetEntityPtr78(ent);
                            if ((*(u64*)(ptr + 0xC8) & 0x200000000ULL) != 0 &&
                                (*(s32*)(carBelow + 0x17C) == 1 || *(s32*)(carBelow + 0x17C) == 0xE9)) {
                                ok = false;
                            }
                            if (ok) {
                                FUN_00248d48(this, carBelow);
                            }
                        } else if (((*(u64*)(carBelow + 0x48) >> 4) & 0x1F) == 7) {
                            FUN_003bb670(ped, 0x11, carBelow);
                        } else if (*(s32*)(ped + 0x820) == 0) {
                            s32 ps2 = *(s32*)(ped + 0x8C4);
                            if (ps2 != 0x16 && ps2 != 0x10 && ps2 != 0x2D) {
                                bool handled = false;
                                if (*(s32*)(carBelow + 0x354) == 2 && (*(u64*)(ped + 0xE8) & 0x10000000000ULL) == 0 && *(s32*)(carBelow + 0x384) == 0) {
                                    handled = true;
                                    if (FUN_003e9930(carBelow) != 0) {
                                        FUN_003bb670(ped, 0x12, carBelow);
                                        *(s16*)(ped + 0x8F2) = 10;
                                        FUN_00219cb8(ped, 1);
                                        FUN_003017e0(ped, carBelow, *(s16*)(ped + 0x8F2), 1);
                                    }
                                }
                                if (!handled) {
                                    if (*(s32*)(carBelow + 0x354) == 1) {
                                        if (*(s32*)(carBelow + 0x384) == 0 && FUN_003e9930(carBelow, ped) != 0) {
                                            *(s16*)(ped + 0x8F2) = 0;
                                            FUN_00219cb8(ped, 1);
                                            FUN_003017e0(ped, carBelow, *(s16*)(ped + 0x8F2), 1);
                                        }
                                    } else {
                                        *(u64*)(carBelow + 0x268) |= 2ULL;
                                        m_nCarCheckCounter = 0;
                                        FUN_003bb670(ped, 0x12, carBelow);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (m_bInRemoteMode != 0) {
        u32 timeWithoutRemoteCar = D_004CD104 - m_nTimeLostRemoteCar;
        if (D_004CD16C - m_nTimeLostRemoteCar < 1000 && timeWithoutRemoteCar >= 1000 && m_WBState == WBSTATE_PLAYING && m_nTimeLastHealthLoss != 0) {
            FUN_0037c3f8(D_006F44D0, 0, 0, 0);
            FUN_00376d90(1.0f, D_006F44D0, 0);
        }
        if (timeWithoutRemoteCar > 2000) {
            if (m_WBState == WBSTATE_PLAYING && m_nTimeLastHealthLoss != 0) {
                FUN_0037c0e8(D_006F44D0);
                FUN_0037c3f8(D_006F44D0, 0, 0, 0);
                FUN_00376d90(1.0f, D_006F44D0, 1);
                FUN_00378dd8(D_006F44D0);
                FUN_002f4d30();
                FUN_003606c8();
                FUN_003cba50(0);
                FUN_002f4960();
            }
            m_bInRemoteMode = 0;
            CPlayerInfo* curPlayer = &((CPlayerInfo*)D_004E4910)[D_004CD128];
            if (curPlayer->m_pRemoteVehicle != NULL) {
                u8* rv = (u8*)curPlayer->m_pRemoteVehicle;
                *(u64*)(rv + 0x48) |= 0x100000000ULL;
                curPlayer->m_pRemoteVehicle = NULL;
            }
            u8* fv = (u8*)FUN_0024a2d0();
            if (fv != NULL) {
                *(u64*)(fv + 0x48) &= ~0x1F0ULL;
            }
        }
    }

    if ((D_004CD124 & 0x1F) == 0) {
        u8* fv = (u8*)FUN_0024a2d0();
        if (fv != NULL && FUN_00219d50(ped) != 0 && *(f32*)(fv + 0x28) < 0.0f) {
            f32* vel = (f32*)(fv + 0x140);
            if (SqrtF(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]) < 0.050000004f &&
                (*(s32*)(fv + 0x354) == 0 || *(s32*)(fv + 0x354) == 1 || *(s32*)(fv + 0x354) == 2) &&
                (*(u64*)(fv + 0xE8) & 0x10000000000ULL) == 0) {
                if (*(f32*)(fv + 0x28) < -0.5f) {
                    m_nUpsideDownCounter += 2;
                } else {
                    m_nUpsideDownCounter++;
                }
            } else {
                m_nUpsideDownCounter = 0;
            }
        } else {
            m_nUpsideDownCounter = 0;
        }
        if (m_nUpsideDownCounter > 6) {
            u8* fv2 = (u8*)FUN_0024a2d0();
            if ((*(u64*)(fv2 + 0x260) & 0x4000000000000000ULL) != 0) {
                f32 h = *(f32*)(fv2 + 0x27C);
                *(f32*)(fv2 + 0x27C) = h < 249.0f ? h : 249.0f;
                if (*(s32*)(fv2 + 0x354) == 0) {
                    FUN_003f4828(fv2 + 0x3B0, 0xE1);
                    *(u32*)(fv2 + 0x7D0) = 0;
                }
            }
        }
    }

    u8* fv = (u8*)FUN_0024a2d0();
    if (fv == NULL) {
        u8* fp = (u8*)FUN_0024a430();
        if ((*(u64*)(fp + 0xE8) & 0x10000000000ULL) == 0) {
            D_004CD38C += *(f32*)(fp + 0x108);
        } else {
            D_004CD388 += *(f32*)(fp + 0x108);
        }
    } else {
        *(u8*)(fv + 0x138) = 0xFF;
        for (s32 i = 0; i < (s32)*(u8*)(fv + 0x235); i++) {
            s32 p = FUN_003f3968(fv, i);
            if (p != 0) {
                *(u8*)(p + 0x138) = 0;
            }
        }
        if (*(s16*)(fv + 0x56) != -1000) {
            s32 app = FUN_003e6938(fv);
            if (app == 5 || app == 3) {
                D_004CD378 += *(f32*)(fv + 0x108);
            }
            if (app == 1) {
                D_004CD37C += *(f32*)(fv + 0x108);
            }
            if (app == 2) {
                D_004CD380 += *(f32*)(fv + 0x108);
            }
            if (app == 4) {
                D_004CD384 += *(f32*)(fv + 0x108);
            }
        }
    }

    u8* ped2 = (u8*)m_pPed;
    s32 wantedLevel = *(s32*)(ped2 + 0x920);
    if (wantedLevel == 0) {
        m_fMediaAttention = 0.0f;
    } else {
        f32 maxDelta = 0.0f;
        if (D_0050BFE0 == 0) {
            D_0050BFE0 = 1;
        }
        if (D_004CD104 / 20000 != D_004CD16C / 20000) {
            CVectorPad pos = FUN_0024a150();
            f32 dx = D_0050BFD0 - pos.x;
            f32 dy = D_0050BFD4 - pos.y;
            f32 dz = D_0050BFD8 - pos.z;
            D_004873F8 = (SqrtF(dx * dx + dy * dy + dz * dz) >= 10.0f) ? 1 : 0;
            CVectorPad pos2 = FUN_0024a150();
            D_0050BFD0 = pos2.x;
            D_0050BFD4 = pos2.y;
            D_0050BFD8 = pos2.z;
            D_0050BFDC = *(u32*)&pos2.pad;
            CVectorPad pos3 = FUN_0024a150();
            D_004873FC = (FUN_00268880(60.0f, D_00487490, &pos3, 0, 1, 0, 0, 0, 0) != 0) ? 1 : 0;
        }
        switch (wantedLevel) {
            case 1: maxDelta = 31.0f; break;
            case 2: maxDelta = 62.0f; break;
            case 3: maxDelta = 125.0f; break;
            case 4: maxDelta = 250.0f; break;
            case 5: maxDelta = 500.0f; break;
            case 6: maxDelta = 1000.0f; break;
            default: break;
        }
        f32 inc = (maxDelta - m_fMediaAttention) * 0.0001f * D_004CD110;
        if (inc < 0.0f || (D_004873F8 != 0 && D_004873FC != 0 && FUN_0040d420() == 0 && FUN_0040d438() == 0 && D_00489F7C == 0)) {
            m_fMediaAttention += inc;
        }
    }
    if (m_fMediaAttention >= D_004CD390) {
        D_004CD390 = m_fMediaAttention;
    }
    if (m_nMoney > 99999999) {
        m_nMoney = 99999999;
    }
    if (m_nVisibleMoney > 99999999) {
        m_nVisibleMoney = 99999999;
    }
}

extern "C" {
void FUN_002473c0(void) {
    ((CPlayerInfo*)D_004E4910)[D_004CD128].Process();
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_002473c0);
#endif

INCLUDE_ASM("asm/nonmatchings/playerinfo", func_00248D24);

s32 FUN_00248d28(u8* p) {
    return (*(s32*)(p + 4) != 0) ? 1 : (*(s32*)(p + 0xE8) != 0);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00248d48(CPlayerInfo* p, u8* veh) {
    u8* ent = *(u8**)(veh + 0x160);
    u8* ptr = GetEntityPtr78(ent);
    if ((*(u64*)(ptr + 0xC8) & 0x200000000ULL) == 0) {
        ptr = GetEntityPtr78(ent);
        if (*(s8*)(ptr + 0xCE) >= 0) {
            return;
        }
    } else {
        s16 model = *(s16*)(veh + 0x56);
        if (model == 0xF6 || model == 0x113) {
            return;
        }
        ptr = GetEntityPtr78(ent);
        if (*(f32*)(ptr + 0x38) < 0.7f && *(s32*)(veh + 0x17C) != 6) {
            return;
        }
        u32 dummy[4];
        if (FUN_00303f38(p->m_pPed, veh, dummy) != 10) {
            return;
        }
        if (FUN_00304438(p->m_pPed, veh, dummy) == 0) {
            return;
        }
        ptr = GetEntityPtr78(ent);
        f32 vx = *(f32*)(ptr + 0x60);
        f32 vy = *(f32*)(ptr + 0x64);
        if (SqrtF(vx * vx + vy * vy) > 0.0125f) {
            return;
        }
        void* vt = *(void**)(ent + 0x84);
        typedef s32 (*Fn)(void*);
        if (((Fn)(*(void**)((u8*)vt + 0x24)))(ent) == 2) {
            s32 type = FUN_00214ac0(FUN_0024a430());
            if (type == 1) {
                ptr = GetEntityPtr78(ent);
                if (*(s32*)(ptr + 0x290) == 7) {
                    return;
                }
            }
            if (type == 2) {
                ptr = GetEntityPtr78(ent);
                if (*(s32*)(ptr + 0x290) == 8) {
                    return;
                }
            }
        }
    }
    ptr = GetEntityPtr78(ent);
    if (*(u8*)(ptr + 0xC1) == 0 && p->m_nCarCheckCounter == 0) {
        p->m_nCarCheckCounter = 0x14;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_00248d48);
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CPlayerInfo::SavePlayerInfo(u8* buf, u32* size) {
    CPlayerInfo* player = &((CPlayerInfo*)D_004E4910)[D_004CD128];
    *size = sizeof(CPlayerInfo);

#define CopyToBuf(buf, data) __builtin_memcpy(buf, &data, sizeof(data)); buf += sizeof(data);
    CopyToBuf(buf, player->m_nMoney);
    CopyToBuf(buf, player->m_WBState);
    CopyToBuf(buf, player->m_nWBTime);
    CopyToBuf(buf, player->m_nTrafficMultiplier);
    CopyToBuf(buf, player->m_fRoadDensity);
    CopyToBuf(buf, player->m_nVisibleMoney);
    CopyToBuf(buf, player->m_bInfiniteSprint);
    CopyToBuf(buf, player->m_bFastReload);
    CopyToBuf(buf, player->m_bFireproof);
    CopyToBuf(buf, player->m_nMaxHealth);
    CopyToBuf(buf, player->m_nMaxArmour);
    CopyToBuf(buf, player->m_bGetOutOfJailFree);
    CopyToBuf(buf, player->m_bGetOutOfHospitalFree);
    CopyToBuf(buf, player->m_bDriveByAllowed);
    CopyToBuf(buf, player->m_aPlayerName);
    CopyToBuf(buf, player->m_nBustedAudioStatus);
    CopyToBuf(buf, player->m_nCurrentBustedAudio);
#undef CopyToBuf
}

extern "C" {
void FUN_00249080(void* p, u8* buf, u32* size) {
    ((CPlayerInfo*)p)->SavePlayerInfo(buf, size);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_00249080);
#endif

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CPlayerInfo::LoadPlayerInfo(u8* buf, u32 size) {
    CPlayerInfo* player = &((CPlayerInfo*)D_004E4910)[D_004CD128];

#define CopyFromBuf(buf, data) __builtin_memcpy(&data, buf, sizeof(data)); buf += sizeof(data);
    CopyFromBuf(buf, player->m_nMoney);
    CopyFromBuf(buf, player->m_WBState);
    CopyFromBuf(buf, player->m_nWBTime);
    CopyFromBuf(buf, player->m_nTrafficMultiplier);
    CopyFromBuf(buf, player->m_fRoadDensity);
    CopyFromBuf(buf, player->m_nVisibleMoney);
    CopyFromBuf(buf, player->m_bInfiniteSprint);
    CopyFromBuf(buf, player->m_bFastReload);
    CopyFromBuf(buf, player->m_bFireproof);
    CopyFromBuf(buf, player->m_nMaxHealth);
    CopyFromBuf(buf, player->m_nMaxArmour);
    CopyFromBuf(buf, player->m_bGetOutOfJailFree);
    CopyFromBuf(buf, player->m_bGetOutOfHospitalFree);
    CopyFromBuf(buf, player->m_bDriveByAllowed);
    CopyFromBuf(buf, player->m_aPlayerName);
    CopyFromBuf(buf, player->m_nBustedAudioStatus);
    CopyFromBuf(buf, player->m_nCurrentBustedAudio);
#undef CopyFromBuf
}

extern "C" {
void FUN_002493b0(void* p, u8* buf, u32 size) {
    ((CPlayerInfo*)p)->LoadPlayerInfo(buf, size);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_002493b0);
#endif

void FUN_00249f38(f32 dist, void* p, u8* ped, u8* player, f32* bestScore, u8** bestPed);

static inline CVectorPad GetEntityBoundCentre(u8* ent) {
    f32* colBound = *(f32**)(D_00486518[*(s16*)(ent + 0x56)] + 0x14);
    f32* m = (f32*)ent;
    CVectorPad out;
    out.x = m[0] * colBound[0] + m[4] * colBound[1] + m[8] * colBound[2] + m[12];
    out.y = m[1] * colBound[0] + m[5] * colBound[1] + m[9] * colBound[2] + m[13];
    out.z = m[2] * colBound[0] + m[6] * colBound[1] + m[10] * colBound[2] + m[14];
    return out;
}

#ifdef NON_MATCHING
} // extern "C"
// Logic-verified against SLUS_215.90
void CPlayerInfo::FindClosestCarSectorList(CPtrList& carList, CPed* ped, f32 unk1, f32 unk2, f32 unk3, f32 unk4, f32* lastCloseness, CVehicle** closestCarOutput, s32 checkLOS) {
    CPtrNodeDoubleLink* node = *(CPtrNodeDoubleLink**)&carList;
    if (node == NULL) {
        return;
    }
    f32 maxDist = 10.0f;
    u8* pedPtr = (u8*)ped;
    do {
        u8* ent = (u8*)node->pItem;
        node = node->pPrev;
        s32 cond = FUN_00247258(ent);
        if (*(u16*)(ent + 0x54) != D_00486468) {
            u64 flags = *(u64*)(ent + 0x48);
            u64 type = flags & 0xE;
            if (((flags >> 9) & 1) != 0 && (type == 4 || cond != 0)) {
                *(u16*)(ent + 0x54) = D_00486468;
                u64 flags2;
                if (type == 0xE) {
                    u8* ptr = GetEntityPtr78(*(u8**)(ent + 0x160));
                    flags2 = *(u64*)(ptr + 0xC8) >> 0x23;
                } else {
                    flags2 = *(u64*)(ent + 0x268) >> 10;
                }
                u64 flags3 = *(u64*)(ent + 0x48);
                u32 status = (u32)(flags3 >> 4) & 0x1F;
                if (status != 5 && status != 6 && (flags2 & 1) == 0) {
                    bool isSpecial = false;
                    if ((flags3 & 0xE) == 0xE) {
                        if (((flags3 >> 0x30) & 1) != 0) {
                            s32 t = *(s32*)(ent + 0x17C);
                            isSpecial = (t == 8 || t == 6);
                        }
                    } else if ((flags3 & 0xE) == 4) {
                        s32 t = *(s32*)(ent + 0x354);
                        isSpecial = (t == 8 || t == 6);
                    }
                    f32 upZ = *(f32*)(ent + 0x28);
                    if (upZ > 0.3f || isSpecial) {
                        f32 zTol = 2.0f;
                        if (((*(u64*)(pedPtr + 0xE8) >> 0x28) & 1) != 0 && (flags3 & 0xE) == 4 && *(s32*)(ent + 0x354) == 1) {
                            zTol = 2.6f;
                        }
                        CVectorPad centre = GetEntityBoundCentre(ent);
                        if (fabsf(*(f32*)(pedPtr + 0x38) - centre.z) < zTol) {
                            CVectorPad c2 = GetEntityBoundCentre(ent);
                            f32 dx = *(f32*)(pedPtr + 0x30) - c2.x;
                            f32 dy = *(f32*)(pedPtr + 0x34) - c2.y;
                            f32 dist = SqrtF(dx * dx + dy * dy);
                            if (dist <= maxDist) {
                                if (checkLOS != 0) {
                                    u8 colPoint[4];
                                    CVectorPad c3 = GetEntityBoundCentre(ent);
                                    if (FUN_001908c0(pedPtr + 0x30, &c3, colPoint, &centre, 1, 0, 0, 0) == 1) {
                                        continue;
                                    }
                                }
                                if (FUN_00261280(ent) == 0) {
                                    FUN_00249f38(dist, this, ent, pedPtr, lastCloseness, (u8**)closestCarOutput);
                                }
                            }
                        }
                    }
                }
            }
        }
    } while (node != NULL);
}

extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_002496b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (mtc1 hazard nop diff only)
void FUN_00249f38(f32 dist, void* p, u8* ped, u8* player, f32* bestScore, u8** bestPed) {
    f32 heading = FUN_0044a648(*(f32*)(player + 0x14), *(f32*)(player + 0x10));
    if (heading < 0.0f) {
        heading += 6.2831855f;
    }
    f32 dx = *(f32*)(ped + 0x30) - *(f32*)(player + 0x30);
    f32 dy = *(f32*)(ped + 0x34) - *(f32*)(player + 0x34);
    f32 angle = FUN_0044a648(dy, dx);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    f32 diff = FUN_00369178(heading - angle);
    f32 score = (10.0f - dist) * (1.0f - fabsf(diff) * 0.15915494f);
    if (*bestScore < score) {
        *bestScore = score;
        *bestPed = ped;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_00249f38);
#endif

CVectorPad FUN_0024a060(u8** p) {
    if (FUN_00219d50(*p) != 0) {
        u8* veh = *(u8**)(*p + 0x480);
        if (veh != NULL) {
            return *(CVectorPad*)(veh + 0x140);
        }
    }
    return *(CVectorPad*)(*p + 0x140);
}

CVectorPad FUN_0024a0d8(u8** p) {
    if (FUN_00219d50(*p) != 0) {
        u8* veh = *(u8**)(*p + 0x480);
        if (veh != NULL) {
            return *(CVectorPad*)(veh + 0x30);
        }
    }
    return *(CVectorPad*)(*p + 0x30);
}

CVectorPad FUN_0024a150(void) {
    if (FUN_00219d50(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190)) != 0) {
        u8* veh = *(u8**)(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x480);
        if (veh != NULL) {
            return *(CVectorPad*)(veh + 0x30);
        }
    }
    return *(CVectorPad*)(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x30);
}

void* FUN_0024a238(void) {
    if (FUN_00219d50(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190)) != 0) {
        u8* veh = *(u8**)(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x480);
        if (veh != NULL) {
            return veh + 0x140;
        }
    }
    return *(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x140;
}

void* FUN_0024a2d0(void) {
    u8* ped = *(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190);
    if (ped == NULL) {
        return NULL;
    }
    if (FUN_00219d50(ped) == 0) {
        return NULL;
    }
    return *(void**)(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x480);
}

void* FUN_0024a350(void) {
    if (FUN_00219d50(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190)) != 0) {
        u8* veh = *(u8**)(*(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190) + 0x480);
        if (veh != NULL) {
            return veh;
        }
    }
    return *(u8**)(D_004E4910 + (u32)D_004CD128 * 0x190);
}

void* FUN_0024a3e0(void) {
    if (FUN_0024a2d0() != NULL && *(s32*)((u8*)FUN_0024a2d0() + 0x354) == 3) {
        return FUN_0024a2d0();
    }
    return NULL;
}

void* FUN_0024a430(void) {
    return *(void**)(D_004E4910 + (u32)D_004CD128 * 0x190);
}

struct CPlayerInfoSlot {
    u8* ped;
    u8* remote;
    u8 pad[0x188];
};

static inline f32 GetHeadingInline(u8* ent) {
    f32 x = -*(f32*)(ent + 0x10);
    f32 y = *(f32*)(ent + 0x14);
    if (x == 0.0f && y == 0.0f) {
        return 0.0f;
    }
    return FUN_0044a648(x, y);
}

void* FUN_0024a458(s32 idx) {
    u8* ent;
    if (D_0048A9A4 != 0) {
        ent = D_006F44D0;
    } else {
        CPlayerInfoSlot* slot = (CPlayerInfoSlot*)(D_004E4910 + idx * 0x190);
        if (slot->remote != NULL) {
            return slot->remote + 0x30;
        }
        if (FUN_0024a2d0() == NULL) {
            ent = slot->ped;
        } else {
            ent = (u8*)FUN_0024a2d0();
        }
    }
    return ent + 0x30;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (v0 vs v1 register diff only)
void* FUN_0024a4d0(void) {
    u8* ent;
    if (D_0048A9A4 != 0) {
        ent = D_006F44D0;
    } else {
        CPlayerInfoSlot* slots = (CPlayerInfoSlot*)D_004E4910;
        if (slots[D_004CD128].remote != NULL) {
            return slots[D_004CD128].remote + 0x30;
        }
        if (FUN_0024a2d0() == NULL) {
            ent = slots[D_004CD128].ped;
        } else {
            ent = (u8*)FUN_0024a2d0();
        }
    }
    return ent + 0x30;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a4d0);
#endif

f32 FUN_0024a568(void) {
    CPlayerInfoSlot* slots = (CPlayerInfoSlot*)D_004E4910;
    if (slots[D_004CD128].remote != NULL) {
        return GetHeadingInline(slots[D_004CD128].remote);
    }
    if (FUN_0024a2d0() != NULL) {
        return GetHeadingInline((u8*)FUN_0024a2d0());
    }
    return GetHeadingInline(slots[D_004CD128].ped);
}

s32 FUN_0024a650(u8* p) {
    return *(u8*)(p + 0xE0) == 1;
}

s32 FUN_0024a660(u8* p) {
    return *(u8*)(p + 0xE0) == 2;
}

void FUN_0024a670(u8* p) {
    if (*(u8*)(p + 0xE0) == 0) {
        if (D_0048F374 == NULL) {
            FUN_00470cf8();
        }
        u16* scriptVar = (u16*)FUN_0031da80(D_0048F374, 0);
        if (*scriptVar == 0) {
            *(u8*)(p + 0xE0) = 1;
            *(u32*)(p + 0xE4) = D_004CD104;
            FUN_002a9e20();
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = (u8*)FUN_003fb340(FUN_002bd148(5000));
            }
            void* msg = FUN_003fb1a8(D_0048A2A0, D_004ADE18);
            FUN_003af508(msg, 4000, 2);
            D_004CD394++;
            u8* ped = (u8*)FUN_0024a430();
            if (ped != NULL) {
                *(u64*)(ped + 0x1D0) &= ~1ULL;
                *(u64*)(ped + 0x1D0) &= ~0x0000040000000000ULL;
            }
        }
    }
}

void FUN_0024a770(u8* p) {
    if (*(u8*)(p + 0xE0) == 0) {
        if (D_0048F374 == NULL) {
            FUN_00470cf8();
        }
        u16* scriptVar = (u16*)FUN_0031da80(D_0048F374, 0);
        if (*scriptVar == 0) {
            *(u8*)(p + 0xE0) = 2;
            *(u32*)(p + 0xE4) = D_004CD104;
            *(u8*)(p + 0x184) = 0;
            FUN_002a9e20();
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = (u8*)FUN_003fb340(FUN_002bd148(5000));
            }
            void* msg = FUN_003fb1a8(D_0048A2A0, D_004ADE20);
            FUN_00318f20();
            FUN_003af508(msg, 5000, 2);
            D_004CD398++;
            u8* ped = (u8*)FUN_0024a430();
            if (ped != NULL) {
                *(u64*)(ped + 0x1D0) &= ~1ULL;
                *(u64*)(ped + 0x1D0) &= ~0x0000040000000000ULL;
            }
        }
    }
}

void FUN_0024a880(u8* p) {
    if (*(u8*)(p + 0xE0) == 0) {
        *(u8*)(p + 0xE0) = 3;
        *(u32*)(p + 0xE4) = D_004CD104;
        FUN_002a9e20();
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (sltiu vs beq/bne diff on 0x11/0x12)
void FUN_0024a8c0(u8** p, s32 veh) {
    if (veh == 0 || veh == *(s32*)(*p + 0x480)) {
        if (*(s32*)(*p + 0x8C4) == 0x3B || *(s32*)(*p + 0x8C4) == 0x3D) {
            FUN_003021c0();
        }
    }
    if (*(s32*)(*p + 0x8A4) == 0x11 || *(s32*)(*p + 0x8A4) == 0x12) {
        FUN_003bc778();
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a8c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff around FUN_002e3448 call only)
void FUN_0024a940(u8** p, s32 on) {
    if (on != 0) {
        *(u64*)(*p + 0x918) |= 0x0002000000000000ULL;
        FUN_00199a20();
        u8* pad = FUN_002852a8(0);
        *(u16*)(pad + 0x96) |= 0x20;
        FUN_00285230();
        *(u64*)(*p + 0x48) |= 0x40000000ULL;
        *(u64*)(*p + 0x48) |= 0x04000000ULL;
        *(u64*)(*p + 0x48) |= 0x08000000ULL;
        *(u64*)(*p + 0x48) |= 0x00040000ULL;
        *(u64*)(*p + 0x48) |= 0x10000000ULL;
        *(u64*)(*p + 0x48) |= 0x20000000ULL;
        *(u64*)(*p + 0xCC8) &= ~0x0000100000000000ULL;
        FUN_00238038(*p);
        FUN_0024a8c0(p, 0);
        {
            CVectorPad pos = FUN_0024a0d8(p);
            FUN_002be9f8(4000.0f, D_0051D7D0, &pos);
        }
        {
            CVectorPad pos = FUN_0024a0d8(p);
            FUN_002e3448(4000.0f, &pos);
        }
        FUN_00181b78();
        FUN_00198c78(0);
        {
            CVectorPad pos = FUN_0024a0d8(p);
            FUN_00198d20(4000.0f, &pos);
        }
    } else {
        *(u64*)(*p + 0x918) &= ~0x0002000000000000ULL;
        u8* pad = FUN_002852a8(0);
        *(u16*)(pad + 0x96) &= ~0x20;
        *(u64*)(*p + 0x48) &= ~0x40000000ULL;
        *(u64*)(*p + 0x48) &= ~0x04000000ULL;
        *(u64*)(*p + 0x48) &= ~0x08000000ULL;
        *(u64*)(*p + 0x48) &= ~0x00040000ULL;
        *(u64*)(*p + 0x48) &= ~0x10000000ULL;
        *(u64*)(*p + 0x48) &= ~0x20000000ULL;
        *(u64*)(*p + 0xCC8) = (*(u64*)(*p + 0xCC8) & ~0x0000100000000000ULL) | 0x0000100000000000ULL;
        FUN_00198c78(1);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerinfo", FUN_0024a940);
#endif

void FUN_0024abc0(u8* p, u8* attacker) {
    u8* veh = *(u8**)(p + 4);
    if (veh != NULL && (*(u64*)(veh + 0x48) & 0x100000000ULL) == 0) {
        FUN_002749b8(attacker);
        if (attacker != NULL) {
            void* vt = *(void**)(*(u8**)(p + 4) + 0x5C);
            typedef void (*Fn)(void*, void*, s32);
            ((Fn)(*(void**)((u8*)vt + 0xA8)))(*(void**)(p + 4), FUN_0024a430(), 0);
        }
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerinfo", func_0024AC40);

} // extern "C"
