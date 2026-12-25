#include "CVector.h"

class CRunningScript {
public:
    u8 pad00[0x10];
    u32 m_nIp;            // 0x10
    u8 pad14[0x1F2];
    u16 m_nAndOrState;    // 0x206
    u8 pad208;
    u8 m_bCondResult;     // 0x209
    u8 pad20A[2];
    u8 m_bNotFlag;        // 0x20C

    inline void UpdateCompareFlag(bool flag) {
        if (m_bNotFlag) {
            flag = !flag;
        }
        if (m_nAndOrState == 0) {
            m_bCondResult = flag;
            return;
        }
        if (m_nAndOrState-- <= 8) {
            m_bCondResult = m_bCondResult && flag;
            return;
        }
        m_bCondResult = m_bCondResult ? 1 : (u8)flag;
        if (m_nAndOrState < 21) {
            m_nAndOrState = 0;
        }
    }
};

static inline f32 Sqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

class CVector2D {
public:
    f32 x, y;
    inline CVector2D() {}
    inline CVector2D(f32 x, f32 y) : x(x), y(y) {}
    inline CVector2D(const CVector2D& o) : x(o.x), y(o.y) {}
    inline f32 Magnitude() const { return Sqrt(x * x + y * y); }
};

static inline CVector2D operator-(const CVector2D& left, const CVector2D& right) {
    CVector2D r;
    r.x = left.x - right.x;
    r.y = left.y - right.y;
    return r;
}

static inline f32 DotProduct2D(const CVector2D& v1, const CVector2D& v2) {
    return v1.x * v2.x + v1.y * v2.y;
}

extern "C" {
    extern s32 ScriptParams[] __asm__("D_0050DEF8");

    s32* FUN_00255168(CRunningScript* script, u32* pIp, s16 type);
    void CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s16 count, s32* params) __asm__("FUN_00254b90");
    void CRunningScript_StoreParameters(CRunningScript* script, u32* pIp, s16 count) __asm__("FUN_00254f70");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
    f32 GameCos(f32 x) __asm__("FUN_0044a0e0");
    f32 CGeneral_GetAngleBetweenPoints(f32 x1, f32 y1, f32 x2, f32 y2) __asm__("FUN_003690b0");
}

#define GET_INT_PARAM(i) (ScriptParams[i])
#define GET_FLOAT_PARAM(i) (*(f32*)&ScriptParams[i])

static inline void SetFloatParam(s32 idx, f32 val) {
    union {
        f32 f;
        s32 i;
    } u;
    u.f = val;
    ScriptParams[idx] = u.i;
}

extern "C" {

s64 FUN_00100080(CRunningScript* script) {
    s32* ptr = FUN_00255168(script, &script->m_nIp, 2);
    *ptr = GetRandomNumber() & 0xFFFF;
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// COMMAND_SQRT
s64 GetSquareRoot(CRunningScript* script) __asm__("FUN_001000c0");
s64 GetSquareRoot(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    SetFloatParam(0, Sqrt(GET_FLOAT_PARAM(0)));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
s64 FUN_001000c0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    register f32 x asm("$f0") = GET_FLOAT_PARAM(0);
    register CRunningScript* a0 asm("$4") = script;
    register u32* a1 asm("$5") = &script->m_nIp;
    register s32 a2 asm("$6") = 1;
    f32 r;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(r) : "f"(x), "r"(a0), "r"(a1), "r"(a2));
    register s32 bits asm("$3");
    __asm__("mfc1 %0,%1" : "=r"(bits) : "f"(r));
    ScriptParams[0] = bits;
    CRunningScript_StoreParameters(a0, a1, a2);
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// COMMAND_GENERATE_RANDOM_FLOAT_IN_RANGE
s64 GenerateRandomFloatInRange(CRunningScript* script) __asm__("FUN_00100138");
s64 GenerateRandomFloatInRange(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    f32 minVal = GET_FLOAT_PARAM(0);
    f32 maxVal = GET_FLOAT_PARAM(1);
    f32 random = RandFloat01();
    SetFloatParam(0, minVal + (maxVal - minVal) * random);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
s64 FUN_00100138(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    f32 lo = GET_FLOAT_PARAM(0);
    f32 hi = GET_FLOAT_PARAM(1);
    f32 r = RandFloat01();
    SetFloatParam(0, lo + (hi - lo) * r);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// COMMAND_GENERATE_RANDOM_INT_IN_RANGE
s64 GenerateRandomIntInRange(CRunningScript* script) __asm__("FUN_001001d0");
s64 GenerateRandomIntInRange(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    s32 minVal = GET_INT_PARAM(0);
    s32 maxVal = GET_INT_PARAM(1);
    u32 random = GetRandomNumber();
    GET_INT_PARAM(0) = minVal + (s32)(((u64)random * (u64)(s64)(maxVal - minVal)) >> 31);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
s64 FUN_001001d0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    s32 minVal = GET_INT_PARAM(0);
    s32 maxVal = GET_INT_PARAM(1);
    u32 r = GetRandomNumber();
    ScriptParams[0] = minVal + (s32)(((u64)r * (u64)(s64)(maxVal - minVal)) >> 31);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#endif

s64 FUN_00100278(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    SetFloatParam(0, GameSin(GET_FLOAT_PARAM(0) * 0.017453294f));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

s64 FUN_001002f8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    SetFloatParam(0, GameCos(GET_FLOAT_PARAM(0) * 0.017453294f));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

s64 FUN_00100378(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    SetFloatParam(0, GET_FLOAT_PARAM(0) * (10.0f / 3.0f));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

s64 FUN_001003f0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    ScriptParams[0] = (s32)((f32)ScriptParams[0] * (10.0f / 3.0f));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// COMMAND_GET_DISTANCE_BETWEEN_2D_POINTS
s64 GetDistanceBetween2DPoints(CRunningScript* script) __asm__("FUN_00100470");
s64 GetDistanceBetween2DPoints(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CVector2D v1;
    v1.x = GET_FLOAT_PARAM(0);
    v1.y = GET_FLOAT_PARAM(1);
    CVector2D v2;
    v2.x = GET_FLOAT_PARAM(2);
    v2.y = GET_FLOAT_PARAM(3);
    CVector2D diff = v1 - v2;
    SetFloatParam(0, diff.Magnitude());
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// COMMAND_GET_DISTANCE_BETWEEN_3D_POINTS
s64 GetDistanceBetween3DPoints(CRunningScript* script) __asm__("FUN_00100530");
s64 GetDistanceBetween3DPoints(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);
    CVectorPad v1;
    v1.x = GET_FLOAT_PARAM(0);
    v1.y = GET_FLOAT_PARAM(1);
    v1.z = GET_FLOAT_PARAM(2);
    CVectorPad v2;
    v2.x = GET_FLOAT_PARAM(3);
    v2.y = GET_FLOAT_PARAM(4);
    v2.z = GET_FLOAT_PARAM(5);
    CVectorPad diff = v1 - v2;
    SetFloatParam(0, diff.Magnitude());
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/script_math", FUN_00100470);
INCLUDE_ASM("asm/nonmatchings/script_math", FUN_00100530);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// COMMAND_GET_DOT_PRODUCT_2D
s64 GetDotProduct2D(CRunningScript* script) __asm__("FUN_00100628");
s64 GetDotProduct2D(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CVector2D v1(GET_FLOAT_PARAM(0), GET_FLOAT_PARAM(1));
    CVector2D v2(GET_FLOAT_PARAM(2), GET_FLOAT_PARAM(3));
    SetFloatParam(0, DotProduct2D(v1, v2));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
s64 FUN_00100628(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    f32 x1 = GET_FLOAT_PARAM(0);
    f32 y1 = GET_FLOAT_PARAM(1);
    f32 x2 = GET_FLOAT_PARAM(2);
    f32 y2 = GET_FLOAT_PARAM(3);
    SetFloatParam(0, DotProduct2D(CVector2D(x1, y1), CVector2D(x2, y2)));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// COMMAND_GET_DOT_PRODUCT
s64 GetDotProduct(CRunningScript* script) __asm__("FUN_001006c8");
s64 GetDotProduct(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);
    CVector v1;
    v1.x = GET_FLOAT_PARAM(0);
    v1.y = GET_FLOAT_PARAM(1);
    v1.z = GET_FLOAT_PARAM(2);
    CVector v2;
    v2.x = GET_FLOAT_PARAM(3);
    v2.y = GET_FLOAT_PARAM(4);
    v2.z = GET_FLOAT_PARAM(5);
    SetFloatParam(0, DotProduct(v1, v2));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
s64 FUN_001006c8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);
    CVectorPad v1;
    v1.x = GET_FLOAT_PARAM(0);
    v1.y = GET_FLOAT_PARAM(1);
    v1.z = GET_FLOAT_PARAM(2);
    CVectorPad v2;
    v2.x = GET_FLOAT_PARAM(3);
    v2.y = GET_FLOAT_PARAM(4);
    v2.z = GET_FLOAT_PARAM(5);
    SetFloatParam(0, DotProduct(v1, v2));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#endif

s64 FUN_00100780(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    SetFloatParam(0, CGeneral_GetAngleBetweenPoints(GET_FLOAT_PARAM(0), GET_FLOAT_PARAM(1), GET_FLOAT_PARAM(2), GET_FLOAT_PARAM(3)));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptBitwiseOr(CRunningScript* script) __asm__("FUN_00100808");
s64 ScriptBitwiseOr(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    ScriptParams[1] |= ScriptParams[0];
    ScriptParams[0] = ScriptParams[1];
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
s64 FUN_00100808(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    register s32 result asm("$3");
    result = ScriptParams[1];
    result |= ScriptParams[0];
    ScriptParams[1] = result;
    ScriptParams[0] = result;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#endif

s64 FUN_00100888(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    ScriptParams[0] = (ScriptParams[1] &= ~ScriptParams[0]);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_00100908(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if ((ScriptParams[1] & ScriptParams[0]) != 0) {
        script->UpdateCompareFlag(true);
    } else {
        script->UpdateCompareFlag(false);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/script_math", FUN_00100908);
#endif

}
