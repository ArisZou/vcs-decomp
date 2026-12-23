#include "common.h"
#include "CParticle.h"

extern "C" {
void ParticleFn_003b9940(void*) __asm__("FUN_003b9940");
void ParticleFn_001e80d0(CParticle*) __asm__("FUN_001e80d0");
f32 RandFloat01() __asm__("FUN_004080b8");
u32 GetRandomNumber() __asm__("FUN_00408058");
void ParticleFn_00228e00() __asm__("FUN_00228e00");
f32 GameSin(f32) __asm__("FUN_0044a2d0");
f32 GameCos(f32) __asm__("FUN_0044a0e0");
s32 CTxdStore_FindTxdSlot(const char*) __asm__("FUN_003a5830");
void CTxdStore_PushCurrentTxd() __asm__("FUN_003a5b40");
void CTxdStore_SetCurrentTxd(s32) __asm__("FUN_003a5ad8");
void CTxdStore_PopCurrentTxd() __asm__("FUN_003a5b68");
void** RwTextureRead(const char*, s32) __asm__("FUN_00346c80");
CParticle* CParticle_AddParticle(f32 fSize, s32 type, const CVectorPad& vecPos, const CVectorPad& vecDir,
                      CEntity* pEntity, s32 nRotationSpeed,
                      s32 nRotation, s32 nCurFrame, s32 nLifeSpan) __asm__("FUN_001e9040");
CParticle* CParticle_AddParticleColor(f32 fSize, s32 type, const CVectorPad& vecPos, const CVectorPad& vecDir,
                      CEntity* pEntity, const RwRGBA& color, s32 nRotationSpeed,
                      s32 nRotation, s32 nCurFrame, s32 nLifeSpan) __asm__("FUN_001e9078");
void ParticleFn_001ebcf0(CParticle* pParticle, CParticle* pPrevParticle, tParticleSystemData* pPSystemData) __asm__("FUN_001ebcf0");
u64 ParticleFn_00443bc8(u32, u32) __asm__("FUN_00443bc8");
f32 FloatToInt(f32) __asm__("FUN_0030c984");
s32 CWorld_ProcessVerticalLine(f32, const void*, void*, void*, s32, s32, s32, s32, s32) __asm__("FUN_001921a0");
f32 CWorld_FindGroundZFor3DCoord(f32, f32, f32, s32*) __asm__("FUN_001967f8");
f32 PowF(f32, f32) __asm__("FUN_0044aa28");
void ParticleFn_00229418() __asm__("FUN_00229418");
void SetRGBA(RwRGBA*, u8, u8, u8, u8) __asm__("FUN_003287d8");
void GetWaterLevelNoWaves(f32, f32, f32, f32*) __asm__("FUN_0026f108");
s32 CCamera_GetLookDirection(void*) __asm__("FUN_003774a8");
void PlayOneShotScriptObject(s32, CParticle*, s32) __asm__("FUN_00154c38");
void CShadows_AddPermanentShadow(u32, u32, u32, u32, u32, u32, s32, u32, const void*, u8, u8, u8, u8, s32) __asm__("FUN_003898e8");
void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
void ParticleFn_0039ff00() __asm__("FUN_0039ff00");
void ParticleFn_0039fde8() __asm__("FUN_0039fde8");
s32 ParticleFn_00476770(void*) __asm__("FUN_00476770");
void ParticleFn_0039fbf0(f32) __asm__("FUN_0039fbf0");
void ParticleFn_003a2c08(f32, f32, f32, f32, f32, const RwRGBA*, u8, u8) __asm__("FUN_003a2c08");
void ParticleFn_003a2ac0(f32, f32, f32, f32, const RwRGBA*, u8, u8) __asm__("FUN_003a2ac0");
s32 CSprite_CalcScreenCoors(const void*, void*, f32*, f32*, s32) __asm__("FUN_0039fc48");
f32 Asin(f32) __asm__("FUN_0044a548");
void ParticleFn_003a18f0(f32, f32, f32, f32, f32, f32, f32, u8, u8, u8, u8, u8) __asm__("FUN_003a18f0");
void ParticleFn_0039ff48(f32, f32, f32, f32, f32, f32, u8, u8, u8, u8, u8) __asm__("FUN_0039ff48");
}

extern s32 m_UserPause __asm__("D_004CD2AC");
extern s32 m_CodePause __asm__("D_004CD11C");
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern f32 Wind __asm__("D_004CD2A4");
extern s8 ms_nGameClockHours __asm__("D_004CD148");
extern s8 ms_nGameClockMinutes __asm__("D_004CD149");
extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
extern f32 TheCamera_m_matrix_pos_w __asm__("D_006F450C");
extern u8 TheCamera_ActiveCam __asm__("D_006F4520");
extern u8 gParticle_006F4678 __asm__("D_006F4678");
extern u8 TheCamera __asm__("D_006F44D0");
extern s32 gParticle_004EFC20 __asm__("D_004EFC20");
extern s32 gParticle_00486D74 __asm__("D_00486D74");
extern f32 gParticle_00486D78 __asm__("D_00486D78");
extern f32 gParticle_00486D7C __asm__("D_00486D7C");
extern s32 gParticle_00486D80 __asm__("D_00486D80");
extern u32 gParticle_00486D68 __asm__("D_00486D68");
extern u32 gpBloodPoolTex __asm__("D_00489190");
extern f32 gParticle_004EFC10 __asm__("D_004EFC10");
extern f32 gParticle_004EFC14 __asm__("D_004EFC14");
extern f32 gParticle_004EFC18 __asm__("D_004EFC18");
extern f32 gParticle_004EFC1C __asm__("D_004EFC1C");
extern f32 gParticle_004EFC24 __asm__("D_004EFC24");
extern s32 gParticle_004883A0 __asm__("D_004883A0");
extern s32 gParticle_0048839C __asm__("D_0048839C");
extern s32 gParticle_004864C8 __asm__("D_004864C8");
extern u8 GsBuffer __asm__("D_00520F90");
extern f32 gParticle_004AB03C __asm__("D_004AB03C");

extern tParticleSystemData* gParticleData __asm__("D_0070F318");
extern CParticle* gParticle_004CD318 __asm__("D_004CD318");
extern CParticle gParticle_004EFC30[750] __asm__("D_004EFC30");
extern f32 gParticle_0072D608[20] __asm__("D_0072D608");
extern f32 CParticle_m_SinTable[1024] __asm__("D_0072D658");
extern f32 CParticle_m_CosTable[1024] __asm__("D_0072E658");
extern void** gParticle_0048775C __asm__("D_0048775C");
extern void** gParticle_00487770 __asm__("D_00487770");
extern void* gParticle_004FE690 __asm__("D_004FE690");
extern void** gParticle_004FE694 __asm__("D_004FE694");
extern void* gParticle_004FE698 __asm__("D_004FE698");
extern void** gParticle_004FE69C __asm__("D_004FE69C");
extern void* gParticle_004FE6A0 __asm__("D_004FE6A0");
extern void** gParticle_004FE6A8[5] __asm__("D_004FE6A8");
extern void* gParticle_004FE6C0[5] __asm__("D_004FE6C0");
extern void* gParticle_004FE6D0 __asm__("D_004FE6D0");
extern void** gParticle_004FE6D4 __asm__("D_004FE6D4");
extern void* gParticle_004FE6D8 __asm__("D_004FE6D8");
extern void** gParticle_004FE6E0[4] __asm__("D_004FE6E0");
extern void* gParticle_004FE6F0[4] __asm__("D_004FE6F0");
extern void** gParticle_004FE700 __asm__("D_004FE700");
extern void* gParticle_004FE704 __asm__("D_004FE704");
extern void** gParticle_004FE708 __asm__("D_004FE708");
extern void* gParticle_004FE70C __asm__("D_004FE70C");
extern void** gParticle_004FE710[5] __asm__("D_004FE710");
extern void* gParticle_004FE728[5] __asm__("D_004FE728");
extern void** gParticle_004FE740[5] __asm__("D_004FE740");
extern void* gParticle_004FE758[5] __asm__("D_004FE758");
extern void** gParticle_004FE770[3] __asm__("D_004FE770");
extern void* gParticle_004FE780[3] __asm__("D_004FE780");
extern void** gParticle_004FE790[4] __asm__("D_004FE790");
extern void* gParticle_004FE7A0[4] __asm__("D_004FE7A0");
extern void** gParticle_004FE7B0 __asm__("D_004FE7B0");
extern void* gParticle_004FE7B4 __asm__("D_004FE7B4");
extern void** gParticle_004FE7B8 __asm__("D_004FE7B8");
extern void* gParticle_004FE7BC __asm__("D_004FE7BC");
extern void** gParticle_004FE7C0 __asm__("D_004FE7C0");
extern void* gParticle_004FE7C4 __asm__("D_004FE7C4");
extern void** gParticle_004FE7C8 __asm__("D_004FE7C8");
extern void** gParticle_004FE7CC __asm__("D_004FE7CC");
extern void* gParticle_004FE7D0 __asm__("D_004FE7D0");
extern void* gParticle_004FE7D4 __asm__("D_004FE7D4");
extern void** gParticle_004FE7D8 __asm__("D_004FE7D8");
extern void** gParticle_004FE7DC __asm__("D_004FE7DC");
extern void* gParticle_004FE7E0 __asm__("D_004FE7E0");
extern void* gParticle_004FE7E4 __asm__("D_004FE7E4");
extern void** gParticle_004FE7E8 __asm__("D_004FE7E8");
extern void* gParticle_004FE7EC __asm__("D_004FE7EC");
extern void** gParticle_004FE7F0[6] __asm__("D_004FE7F0");
extern void* gParticle_004FE808[6] __asm__("D_004FE808");
extern void** gParticle_004FE820 __asm__("D_004FE820");
extern void* gParticle_004FE824 __asm__("D_004FE824");
extern void** gParticle_004FE828 __asm__("D_004FE828");
extern void* gParticle_004FE82C __asm__("D_004FE82C");
extern void** gParticle_004FE830 __asm__("D_004FE830");
extern void* gParticle_004FE834 __asm__("D_004FE834");
extern void** gParticle_004FE838 __asm__("D_004FE838");
extern void* gParticle_004FE83C __asm__("D_004FE83C");
extern void** gParticle_004FE840 __asm__("D_004FE840");
extern void* gParticle_004FE844 __asm__("D_004FE844");
extern void** gParticle_004FE848[4] __asm__("D_004FE848");
extern void* gParticle_004FE858[4] __asm__("D_004FE858");
extern void** gParticle_004FE868[4] __asm__("D_004FE868");
extern void* gParticle_004FE878[4] __asm__("D_004FE878");
extern void** gParticle_004FE888[8] __asm__("D_004FE888");
extern void* gParticle_004FE8A8[8] __asm__("D_004FE8A8");
extern void** gParticle_004FE8C8 __asm__("D_004FE8C8");
extern void* gParticle_004FE8CC __asm__("D_004FE8CC");
extern void** gParticle_004FE8D0 __asm__("D_004FE8D0");
extern void* gParticle_004FE8D4 __asm__("D_004FE8D4");
extern void** gParticle_004FE8D8 __asm__("D_004FE8D8");
extern void* gParticle_004FE8DC __asm__("D_004FE8DC");
extern void** gParticle_004FE8E8 __asm__("D_004FE8E8");
extern void* gParticle_004FE8EC __asm__("D_004FE8EC");
extern void** gParticle_004FE8F0 __asm__("D_004FE8F0");
extern void* gParticle_004FE8F4 __asm__("D_004FE8F4");
extern void** gParticle_004FE8F8 __asm__("D_004FE8F8");
extern void* gParticle_004FE8FC __asm__("D_004FE8FC");
extern void** gParticle_004FE900 __asm__("D_004FE900");
extern void** gParticle_004FE904 __asm__("D_004FE904");
extern void* gParticle_004FE908 __asm__("D_004FE908");
extern void* gParticle_004FE90C __asm__("D_004FE90C");
extern void** gParticle_004FE910 __asm__("D_004FE910");
extern void* gParticle_004FE918 __asm__("D_004FE918");
extern void** gParticle_004FE920 __asm__("D_004FE920");
extern void** gParticle_004FE928 __asm__("D_004FE928");
extern void** gParticle_004FE92C __asm__("D_004FE92C");
extern void** gParticle_004FE930 __asm__("D_004FE930");
extern void* gParticle_004FE938 __asm__("D_004FE938");
extern void* gParticle_004FE93C __asm__("D_004FE93C");
extern void* gParticle_004FE940 __asm__("D_004FE940");
extern void** gParticle_004FE944 __asm__("D_004FE944");
extern void* gParticle_004FE948 __asm__("D_004FE948");
extern void** gParticle_004FE94C __asm__("D_004FE94C");
extern void* gParticle_004FE950 __asm__("D_004FE950");
extern void** gParticle_004FE958 __asm__("D_004FE958");
extern void** gParticle_004FE95C __asm__("D_004FE95C");
extern void** gParticle_004FE960 __asm__("D_004FE960");
extern void* gParticle_004FE968 __asm__("D_004FE968");
extern void* gParticle_004FE96C __asm__("D_004FE96C");
extern void* gParticle_004FE970 __asm__("D_004FE970");

static inline f32 sqrtf(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/stack-frame diff only)
extern "C" void ParticleFn_001e80e0() {
    ParticleFn_003b9940(&gParticleData);
    gParticle_004CD318 = gParticle_004EFC30;
    for (s32 i = 0; i < 750; i++) {
        CParticle* p = &gParticle_004EFC30[i];
        if (i < 749) {
            p->m_pNext = &gParticle_004EFC30[i + 1];
        } else {
            p->m_pNext = NULL;
        }
        p->m_vecPosition.x = 0.0f;
        p->m_vecPosition.y = 0.0f;
        p->m_vecPosition.z = 0.0f;
        p->m_vecVelocity.x = 0.0f;
        p->m_vecVelocity.y = 0.0f;
        p->m_vecVelocity.z = 0.0f;
        p->m_nTimeWhenWillBeDestroyed = 0;
        p->m_nTimeWhenColorWillBeChanged = 0;
        p->m_fSize = 0.2f;
        p->m_fExpansionRate = 0.0f;
        p->m_nColorIntensity = 0xFF;
        p->m_nFadeToBlackTimer = 0;
        p->m_nAlpha = 0xFF;
        p->m_nFadeAlphaTimer = 0;
        p->m_nCurrentFrame = 0;
        p->m_nAnimationSpeedTimer = 0;
        p->m_nRotation = 0;
        p->m_nRotationStep = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/particle", FUN_001e80e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling/rodata layout diff only)
extern "C" void ParticleFn_001e81c8() {
    ParticleFn_001e80e0();
    ParticleFn_00228e00();

    f32 val = -1.0f;
    for (s32 i = 0; i < 20; i++) {
        gParticle_0072D608[i] = val;
        val += 0.1f;
    }

    const f32 degToRad = 0.017453294f;
    for (s32 i = 0; i < 1024; i++) {
        f32 angle = (f32)i * 0.3515625f * degToRad;
        CParticle_m_SinTable[i] = GameSin(angle);
        CParticle_m_CosTable[i] = GameCos(angle);
    }

    s32 txd = CTxdStore_FindTxdSlot("particle");
    CTxdStore_PushCurrentTxd();
    CTxdStore_SetCurrentTxd(txd);

    static const char* smokeNames[] = { "smoke1", "smoke2", "smoke3", "smoke4", "smoke5" };
    for (s32 i = 0; i < 5; i++) {
        gParticle_004FE6A8[i] = RwTextureRead(smokeNames[i], 0);
        gParticle_004FE6C0[i] = *gParticle_004FE6A8[i];
    }

    gParticle_004FE6D4 = RwTextureRead("smokeII_3", 0);
    gParticle_004FE6D8 = *gParticle_004FE6D4;

    static const char* rubberNames[] = { "rubber1", "rubber2", "rubber3", "rubber4", "rubber5" };
    for (s32 i = 0; i < 5; i++) {
        gParticle_004FE710[i] = RwTextureRead(rubberNames[i], 0);
        gParticle_004FE728[i] = *gParticle_004FE710[i];
    }

    static const char* splashNames[] = { "splash1", "splash2", "splash3", "splash4", "splash5" };
    for (s32 i = 0; i < 5; i++) {
        gParticle_004FE740[i] = RwTextureRead(splashNames[i], 0);
        gParticle_004FE758[i] = *gParticle_004FE740[i];
    }

    static const char* watersprayNames[] = { "waterspray1", "waterspray2", "waterspray3" };
    for (s32 i = 0; i < 3; i++) {
        gParticle_004FE770[i] = RwTextureRead(watersprayNames[i], 0);
        gParticle_004FE780[i] = *gParticle_004FE770[i];
    }

    static const char* exploNames[] = { "explo01", "explo02", "explo03", "explo04", "explo05", "explo06" };
    for (s32 i = 0; i < 6; i++) {
        gParticle_004FE7F0[i] = RwTextureRead(exploNames[i], 0);
        gParticle_004FE808[i] = *gParticle_004FE7F0[i];
    }

    static const char* gunflashNames[] = { "gunflash1", "gunflash2", "gunflash3", "gunflash4" };
    for (s32 i = 0; i < 4; i++) {
        gParticle_004FE6E0[i] = RwTextureRead(gunflashNames[i], 0);
        gParticle_004FE6F0[i] = *gParticle_004FE6E0[i];
    }

    gParticle_004FE7B8 = RwTextureRead("raindrop4", 0);
    gParticle_004FE7BC = *gParticle_004FE7B8;

    static const char* splashUpNames[] = { "splash_up1", "splash_up2" };
    void*** pSplashUpTex = &gParticle_004FE7C8;
    void** pSplashUpRas = &gParticle_004FE7D0;
    for (s32 i = 0; i < 2; i++) {
        pSplashUpTex[i] = RwTextureRead(splashUpNames[i], 0);
        pSplashUpRas[i] = *pSplashUpTex[i];
    }

    static const char* birdfNames[] = { "birdf_01", "birdf_02", "birdf_03", "birdf_04" };
    for (s32 i = 0; i < 4; i++) {
        gParticle_004FE868[i] = RwTextureRead(birdfNames[i], 0);
        gParticle_004FE878[i] = *gParticle_004FE868[i];
    }

    static const char* boatsNames[] = { "boats_01", "boats_02", "boats_03", "boats_04", "boats_05", "boats_06", "boats_07", "boats_08" };
    for (s32 i = 0; i < 8; i++) {
        gParticle_004FE888[i] = RwTextureRead(boatsNames[i], 0);
        gParticle_004FE8A8[i] = *gParticle_004FE888[i];
    }

    static const char* cardebrisNames[] = { "cardebris_01", "cardebris_02", "cardebris_03", "cardebris_04" };
    for (s32 i = 0; i < 4; i++) {
        gParticle_004FE848[i] = RwTextureRead(cardebrisNames[i], 0);
        gParticle_004FE858[i] = *gParticle_004FE848[i];
    }

    static const char* carsplashNames[] = { "carsplash_01", "carsplash_02", "carsplash_03", "carsplash_04" };
    for (s32 i = 0; i < 4; i++) {
        gParticle_004FE790[i] = RwTextureRead(carsplashNames[i], 0);
        gParticle_004FE7A0[i] = *gParticle_004FE790[i];
    }

    gParticle_004FE7B0 = RwTextureRead("boatwake2", 0);
    gParticle_004FE7B4 = *gParticle_004FE7B0;
    gParticle_004FE694 = RwTextureRead("flame1", 0);
    gParticle_004FE698 = *gParticle_004FE694;
    gParticle_004FE69C = RwTextureRead("flame5", 0);
    gParticle_004FE6A0 = *gParticle_004FE694;
    gParticle_004FE7C0 = RwTextureRead("rainsmall", 0);
    gParticle_004FE7C4 = *gParticle_004FE7C0;
    gParticle_004FE700 = RwTextureRead("blood", 0);
    gParticle_004FE704 = *gParticle_004FE700;
    gParticle_004FE7D8 = RwTextureRead("gameleaf01_64", 0);
    gParticle_004FE7E0 = *gParticle_004FE7D8;
    gParticle_004FE7DC = RwTextureRead("letter", 0);
    gParticle_004FE7E4 = *gParticle_004FE7DC;
    gParticle_004FE820 = RwTextureRead("cloud3", 0);
    gParticle_004FE824 = *gParticle_004FE820;
    gParticle_004FE828 = RwTextureRead("cloudmasked", 0);
    gParticle_004FE82C = *gParticle_004FE828;
    gParticle_004FE830 = RwTextureRead("bloodsplat2", 0);
    gParticle_004FE834 = *gParticle_004FE830;
    gParticle_004FE7E8 = RwTextureRead("gunge", 0);
    gParticle_004FE7EC = *gParticle_004FE7E8;
    gParticle_004FE840 = RwTextureRead("collisionsmoke", 0);
    gParticle_004FE844 = *gParticle_004FE840;
    gParticle_004FE838 = RwTextureRead("bullethitsmoke", 0);
    gParticle_004FE83C = *gParticle_004FE838;
    gParticle_004FE8C8 = RwTextureRead("gunshell", 0);
    gParticle_004FE8CC = *gParticle_004FE8C8;
    gParticle_004FE708 = RwTextureRead("pointlight", 0);
    gParticle_004FE70C = *gParticle_004FE708;
    gParticle_004FE8D0 = RwTextureRead("spark", 0);
    gParticle_004FE8D4 = *gParticle_004FE8D0;
    gParticle_004FE8D8 = RwTextureRead("gunsmoke3", 0);
    gParticle_004FE8DC = *gParticle_004FE8D8;
    gParticle_004FE8E8 = RwTextureRead("smoke4", 0);
    gParticle_004FE8EC = *gParticle_004FE8E8;
    gParticle_004FE8F0 = RwTextureRead("beastie", 0);
    gParticle_004FE8F4 = *gParticle_004FE8F0;
    gParticle_004FE900 = RwTextureRead("raindrip64", 0);
    gParticle_004FE908 = *gParticle_004FE900;
    gParticle_004FE904 = RwTextureRead("raindripb64", 0);
    gParticle_004FE90C = *gParticle_004FE904;
    gParticle_004FE910 = RwTextureRead("raindrip64_d", 0);
    gParticle_004FE918 = *gParticle_004FE910;
    gParticle_004FE8F8 = RwTextureRead("mphit", 0);
    gParticle_004FE8FC = *gParticle_004FE8F8;
    gParticle_004FE920 = RwTextureRead("firehose", 0);
    gParticle_004FE690 = *gParticle_004FE920;

    gParticle_004FE928 = gParticle_004FE740[0];
    gParticle_004FE92C = gParticle_004FE7CC;
    gParticle_004FE940 = gParticle_004FE7D4;
    gParticle_004FE958 = gParticle_004FE8D0;
    gParticle_004FE930 = gParticle_004FE7C8;
    gParticle_004FE938 = gParticle_004FE758[0];
    gParticle_004FE93C = gParticle_004FE7D0;
    gParticle_004FE968 = gParticle_004FE8D4;
    gParticle_004FE95C = gParticle_0048775C;
    gParticle_004FE96C = *gParticle_0048775C;
    gParticle_004FE960 = gParticle_00487770;
    gParticle_004FE970 = *gParticle_00487770;

    gParticle_004FE944 = RwTextureRead("swimwake", 0);
    gParticle_004FE948 = *gParticle_004FE944;
    gParticle_004FE94C = RwTextureRead("swimwake2", 0);
    gParticle_004FE950 = *gParticle_004FE94C;

    CTxdStore_PopCurrentTxd();

    for (s32 i = 0; i < 90; i++) {
        tParticleSystemData* pData = &gParticleData[i];
        void** ras = NULL;
        switch (i) {
            case 0:
            case 1:
            case 0x23:
            case 0x36:
            case 0x59:
                ras = &gParticle_004FE7C4;
                break;
            case 2:
                ras = &gParticle_004FE8D4;
                break;
            case 3:
            case 4:
            case 0x1d:
            case 0x1e:
            case 0x1f:
            case 0x20:
            case 0x21:
            case 0x33:
            case 0x34:
            case 0x41:
            case 0x58:
                ras = &gParticle_004FE6D8;
                break;
            case 5:
            case 0xc:
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x18:
            case 0x1c:
            case 0x30:
            case 0x31:
            case 0x35:
            case 0x3b:
            case 0x44:
            case 0x56:
                ras = gParticle_004FE6C0;
                break;
            case 6:
                ras = &gParticle_004FE704;
                break;
            case 7:
            case 8:
                ras = &gParticle_004FE834;
                break;
            case 9:
            case 0x3c:
                ras = &gParticle_004FE7E0;
                break;
            case 10:
                ras = &gParticle_004FE7EC;
                break;
            case 0xd:
            case 0x1b:
                ras = &gParticle_004FE698;
                break;
            case 0xe:
            case 0x4a:
                ras = &gParticle_004FE6A0;
                break;
            case 0xf:
            case 0x10:
                ras = gParticle_004FE6F0;
                break;
            case 0x11:
                pData->m_ppRaster = NULL;
                continue;
            case 0x12:
            case 0x2e:
            case 0x42:
                ras = gParticle_004FE728;
                break;
            case 0x13:
                ras = &gParticle_004FE8DC;
                break;
            case 0x17:
                ras = &gParticle_004FE8EC;
                break;
            case 0x19:
            case 0x22:
            case 0x55:
                ras = &gParticle_004FE7BC;
                break;
            case 0x1a:
            case 0x2c:
            case 0x2f:
            case 0x32:
            case 0x4f:
                ras = gParticle_004FE7A0;
                break;
            case 0x24:
            case 0x25:
                ras = gParticle_004FE758;
                break;
            case 0x26:
                ras = &gParticle_004FE7D0;
                break;
            case 0x27:
                ras = gParticle_004FE780;
                break;
            case 0x28:
            case 0x29:
            case 0x2a:
            case 0x2b:
                ras = gParticle_004FE808;
                break;
            case 0x2d:
                ras = &gParticle_004FE7B4;
                break;
            case 0x37:
            case 0x38:
            case 0x39:
            case 0x3a:
            case 0x49:
            case 0x51:
                ras = &gParticle_004FE82C;
                break;
            case 0x3d:
            case 0x43:
                ras = &gParticle_004FE844;
                break;
            case 0x3e:
            case 0x3f:
            case 0x40:
                ras = gParticle_004FE858;
                break;
            case 0x45:
            case 0x46:
            case 0x47:
            case 0x48:
                ras = &gParticle_004FE8CC;
                break;
            case 0x4b:
                ras = &gParticle_004FE938;
                break;
            case 0x4c:
                ras = &gParticle_004FE948;
                break;
            case 0x4d:
                ras = &gParticle_004FE950;
                break;
            case 0x4e:
                ras = &gParticle_004FE6D0;
                break;
            case 0x50:
                ras = &gParticle_004FE968;
                break;
            case 0x52:
                pData->m_ppRaster = (RwRaster**)gParticle_004FE878;
                pData->Flags &= ~4;
                continue;
            case 0x53:
                ras = gParticle_004FE8A8;
                break;
            case 0x54:
                ras = &gParticle_004FE8F4;
                break;
            case 0x57:
                ras = &gParticle_004FE8FC;
                break;
            default:
                continue;
        }
        pData->m_ppRaster = (RwRaster**)ras;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/particle", FUN_001e81c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/stack-frame diff only)
extern "C" void ParticleFn_001e8e70(s32 type, const CVectorPad& vecStart, const CVectorPad& vecEnd,
                              const CVectorPad& vecDir, f32 fPower, CEntity* pEntity,
                              f32 fSize, s32 nRotationSpeed, s32 nRotation,
                              s32 nCurFrame, s32 nLifeSpan) {
    f32 dx = vecEnd.x - vecStart.x;
    f32 dy = vecEnd.y - vecStart.y;
    f32 dz = vecEnd.z - vecStart.z;
    f32 dist = sqrtf(dx * dx + dy * dy + dz * dz) / fPower;
    s32 numSteps = (s32)(dist > 1.0f ? dist : 1.0f);
    f32 invSteps = 1.0f / (f32)numSteps;
    for (s32 i = 0; i < numSteps; i++) {
        f32 t = (f32)i;
        CVectorPad pos;
        pos.x = vecStart.x + t * dx * invSteps;
        pos.y = vecStart.y + t * dy * invSteps;
        pos.z = vecStart.z + t * dz * invSteps;
        CParticle_AddParticle(fSize, type, pos, vecDir, pEntity, nRotationSpeed, nRotation, nCurFrame, nLifeSpan);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/particle", FUN_001e8e70);
#endif

INCLUDE_ASM("asm/nonmatchings/particle", func_001E9038);

extern "C" {
    void ParticleFn_001ebc98(s32 type) __asm__("FUN_001ebc98");
    void ParticleFn_001ec328(s32 arg0, s32 arg1) __asm__("FUN_001ec328");
    void ParticleFn_001ec388() __asm__("FUN_001ec388");
}

extern "C" CParticle* CParticle_AddParticle(f32 fSize, s32 type, const CVectorPad& vecPos, const CVectorPad& vecDir,
                                 CEntity* pEntity, s32 nRotationSpeed,
                                 s32 nRotation, s32 nCurFrame, s32 nLifeSpan) {
    RwRGBA color;
    *(u32*)&color = 0;
    return CParticle_AddParticleColor(fSize, type, vecPos, vecDir, pEntity, color, nRotationSpeed, nRotation, nCurFrame, nLifeSpan);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/stack frame diff only)
extern "C" CParticle* CParticle_AddParticleColor(f32 fSize, s32 type, const CVectorPad& vecPos, const CVectorPad& vecDir,
                                 CEntity* pEntity, const RwRGBA& color, s32 nRotationSpeed,
                                 s32 nRotation, s32 nCurFrame, s32 nLifeSpan) {
    if (m_UserPause != 0 || m_CodePause != 0) {
        return NULL;
    }
    CParticle* p = gParticle_004CD318;
    if (p == NULL) {
        return NULL;
    }
    tParticleSystemData* pData = &gParticleData[type];
    if (pData->m_fCreateRange != 0.0f) {
        f32 dx = TheCamera_m_matrix_pos_x - vecPos.x;
        f32 dy = TheCamera_m_matrix_pos_y - vecPos.y;
        f32 dz = TheCamera_m_matrix_pos_z - vecPos.z;
        if (pData->m_fCreateRange < dx * dx + dy * dy + dz * dz) {
            return NULL;
        }
    }

    p->m_fSize = pData->m_fDefaultInitialRadius;
    p->m_fExpansionRate = pData->m_fExpansionRate;
    if (nLifeSpan == 0) {
        p->m_nTimeWhenWillBeDestroyed = m_snTimeInMilliseconds + pData->m_nLifeSpan;
    } else {
        p->m_nTimeWhenWillBeDestroyed = m_snTimeInMilliseconds + nLifeSpan;
    }

    p->m_nColorIntensity = pData->m_nFadeToBlackInitialIntensity;
    p->m_nFadeToBlackTimer = pData->m_nFadeToBlackAmount;
    if (pData->m_nFadeToBlackTime != 0) {
        p->m_nFadeToBlackTimer = (s16)(pData->m_nFadeToBlackAmount / (s32)(u32)pData->m_nFadeToBlackTime);
    }

    p->m_nAlpha = pData->m_nFadeAlphaInitialIntensity;
    p->m_nFadeAlphaTimer = pData->m_nFadeAlphaAmount;
    if (pData->m_nFadeAlphaTime != 0) {
        p->m_nFadeAlphaTimer = (s16)(pData->m_nFadeAlphaAmount / (s32)(u32)pData->m_nFadeAlphaTime);
    }

    if (nCurFrame == 0) {
        p->m_nCurrentFrame = pData->m_nStartAnimationFrame;
    } else {
        p->m_nCurrentFrame = (u8)nCurFrame;
    }
    p->m_nAnimationSpeedTimer = 0;
    p->m_fZGround = 0.0f;
    p->m_vecPosition = vecPos;
    p->m_vecVelocity = vecDir;
    p->m_nTimeWhenColorWillBeChanged = 0;

    if (color.alpha == 0) {
        p->m_Color = pData->m_RenderColouring;
        if (pData->m_ColorFadeTime != 0) {
            p->m_nTimeWhenColorWillBeChanged = m_snTimeInMilliseconds + pData->m_ColorFadeTime;
        }
        u8 var = pData->m_InitialColorVariation;
        if (var != 0) {
            u32 r = GetRandomNumber();
            s64 d = ParticleFn_00443bc8(r, (u32)var * 2);
            f32 factor = (f32)(s32)((s32)(d >> 32) - (s32)(u32)var) * 0.01f;
            s32 cr = (s32)p->m_Color.red + (s32)((f32)p->m_Color.red * factor);
            s32 cg = (s32)p->m_Color.green + (s32)((f32)p->m_Color.green * factor);
            s32 cb = (s32)p->m_Color.blue + (s32)((f32)p->m_Color.blue * factor);
            if (cr < 0) cr = 0; else if (cr > 255) cr = 255;
            if (cg < 0) cg = 0; else if (cg > 255) cg = 255;
            if (cb < 0) cb = 0; else if (cb > 255) cb = 255;
            p->m_Color.red = (u8)cr;
            p->m_Color.green = (u8)cg;
            p->m_Color.blue = (u8)cb;
        }
    } else {
        p->m_Color = color;
    }

    p->m_nRotation = (s16)nRotation;
    if (nRotationSpeed == 0) {
        p->m_nRotationStep = pData->m_nRotationSpeed;
    } else {
        p->m_nRotationStep = (s16)nRotationSpeed;
    }
    if ((GetRandomNumber() & 1) != 0) {
        p->m_nRotationStep = -p->m_nRotationStep;
    }

    if (pData->m_fPositionRandomError != 0.0f) {
        p->m_vecPosition.x += pData->m_fPositionRandomError * gParticle_0072D608[(GetRandomNumber() & 0xFFFF) % 20];
        p->m_vecPosition.y += pData->m_fPositionRandomError * gParticle_0072D608[(GetRandomNumber() & 0xFFFF) % 20];
        if ((pData->Flags & 0x20) != 0) {
            p->m_vecPosition.z += pData->m_fPositionRandomError * gParticle_0072D608[(GetRandomNumber() & 0xFFFF) % 20];
        }
    }

    if (pData->m_fVelocityRandomError != 0.0f) {
        p->m_vecVelocity.x += pData->m_fVelocityRandomError * gParticle_0072D608[(GetRandomNumber() & 0xFFFF) % 20];
        p->m_vecVelocity.y += pData->m_fVelocityRandomError * gParticle_0072D608[(GetRandomNumber() & 0xFFFF) % 20];
        if ((pData->Flags & 0x20) != 0) {
            p->m_vecVelocity.z += pData->m_fVelocityRandomError * gParticle_0072D608[(GetRandomNumber() & 0xFFFF) % 20];
        }
    }

    if (pData->m_fExpansionRateError != 0.0f && (pData->Flags & 8) == 0) {
        p->m_fExpansionRate += pData->m_fExpansionRateError +
            pData->m_fExpansionRateError * gParticle_0072D608[(GetRandomNumber() & 0xFFFF) % 20];
    }

    if (pData->m_nRotationRateError != 0) {
        s32 range = pData->m_nRotationRateError << 1;
        p->m_nRotationStep += (s16)((s32)(GetRandomNumber() & 0xFFFF) % range) - (s16)pData->m_nRotationRateError;
    }

    if (pData->m_nLifeSpanErrorShape != 0) {
        u32 idx = (GetRandomNumber() & 0xFFFF) % 20;
        f32 rnd = gParticle_0072D608[idx];
        f32 delta;
        if (rnd > 0.0f) {
            delta = rnd * (f32)(u32)pData->m_nLifeSpan * (f32)pData->m_nLifeSpanErrorShape;
        } else {
            delta = (rnd * (f32)(u32)pData->m_nLifeSpan) / (f32)pData->m_nLifeSpanErrorShape;
        }
        p->m_nTimeWhenWillBeDestroyed = (u32)(s32)FloatToInt((f32)p->m_nTimeWhenWillBeDestroyed + delta);
    }

    if ((pData->Flags & 1) != 0) {
        if (gParticle_004EFC20 == 0) {
            gParticle_004EFC20 = 1;
        }
        bool cached = false;
        if (gParticle_00486D74 != 0) {
            if (vecPos.x == gParticle_004EFC10 && vecPos.y == gParticle_004EFC14 && vecPos.z == gParticle_004EFC18) {
                cached = true;
            }
        }
        if (cached) {
            p->m_fZGround = gParticle_004EFC24;
        } else {
            CVectorPad colPos;
            u8 colPoint[16];
            CVectorPad start;
            start.x = p->m_vecPosition.x;
            start.y = p->m_vecPosition.y;
            start.z = p->m_vecPosition.z + 0.5f;
            gParticle_00486D74 = 0;
            if (CWorld_ProcessVerticalLine(-100.0f, &start, &colPos, colPoint, 1, 1, 0, 0, 1) == 0) {
                return NULL;
            }
            if (p->m_vecPosition.z <= colPos.z) {
                return NULL;
            }
            p->m_fZGround = colPos.z;
            gParticle_004EFC10 = vecPos.x;
            gParticle_004EFC24 = colPos.z;
            gParticle_004EFC14 = vecPos.y;
            gParticle_004EFC18 = vecPos.z;
            gParticle_004EFC1C = vecPos.pad;
            gParticle_00486D74 = 1;
        }
    }

    if ((pData->Flags & 0x1000) != 0) {
        if ((pData->Flags & 0x2000) != 0) {
            s32 found = 0;
            gParticle_00486D78 = CWorld_FindGroundZFor3DCoord(vecPos.x, vecPos.y, vecPos.z, &found);
            if (found == 0) {
                return NULL;
            }
            p->m_fZGround = gParticle_00486D78;
        }
        p->m_fZGround = gParticle_00486D78;
    }

    if (type == 0x28) {
        u8 r = (u8)GetRandomNumber();
        p->m_nColorIntensity += (u8)((r & 1) * -30);
        p->m_nAnimationSpeedTimer = (s16)(GetRandomNumber() & 7);
        p->m_fSize = RandFloat01() * 0.5f + 0.3f;
        p->m_vecPosition.z -= RandFloat01() * 0.2f - 0.1f;
    } else if (type == 9) {
        p->m_vecVelocity.z *= (RandFloat01() * 2.5f + 0.5f);
    } else if (type == 0x29) {
        u8 r = (u8)GetRandomNumber();
        p->m_nColorIntensity += (u8)((r & 1) * -30);
        p->m_nAnimationSpeedTimer = (s16)(GetRandomNumber() & 7);
        p->m_fSize = RandFloat01() * 0.59999996f + 0.8f;
        p->m_vecPosition.z -= RandFloat01() * 0.6f - 0.3f;
    } else if (type == 0x2f) {
        p->m_vecPosition.z += pData->m_fPositionRandomError *
            gParticle_0072D608[(GetRandomNumber() & 0xFFFF) % 20] * 20.0f;
    }

    if (fSize != 0.0f) {
        p->m_fSize = fSize;
    }

    gParticle_004CD318 = p->m_pNext;
    p->m_pNext = pData->m_pParticles;
    pData->m_pParticles = p;
    return p;
}

extern "C" void ParticleFn_001e9c90() {
    if (m_UserPause != 0 || m_CodePause != 0) {
        return;
    }
    f32 dt = ms_fTimeStep;
    f32 f50 = PowF(0.5f, dt);
    f32 f80 = PowF(0.8f, dt);
    f32 f90 = PowF(0.9f, dt);
    f32 f95 = PowF(0.95f, dt);
    f32 f96 = PowF(0.96f, dt);
    f32 f99 = PowF(0.99f, dt);
    ParticleFn_00229418();

    if (ms_nGameClockHours == 0x17 && (ms_nGameClockMinutes == 0 || ms_nGameClockMinutes == 0xf || ms_nGameClockMinutes == 0x1e || ms_nGameClockMinutes == 0x2d)) {
        CVectorPad pos, dir;
        pos.x = 557.029f;
        pos.y = -4.0f;
        pos.z = 151.464f;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 2.5f;
        RwRGBA col;
        SetRGBA(&col, 0xFF, 0xFF, 0xFF, 0xFF);
        CParticle_AddParticleColor(2.0f, 0x2c, pos, dir, NULL, col, 0, 0, 1, 0);
    }

    for (s32 sysIdx = 0; sysIdx < 90; sysIdx++) {
        tParticleSystemData* pData = &gParticleData[sysIdx];
        CParticle* p = pData->m_pParticles;
        CParticle* prev = NULL;
        while (p != NULL) {
            CVectorPad wind;
            wind.x = 0.0f;
            wind.y = 0.0f;
            wind.z = 0.0f;
            CVectorPad step;
            step.x = ms_fTimeStep * p->m_vecVelocity.x;
            step.y = ms_fTimeStep * p->m_vecVelocity.y;
            step.z = ms_fTimeStep * p->m_vecVelocity.z;
            CVectorPad nextPos = p->m_vecPosition;
            bool bRemove = false;

            if (pData->m_Type == 0x54) {
                u32 idx = (u32)(s32)((f32)p->m_nRotation * 2.8444445f) & 0x3FF;
                p->m_vecVelocity.z = CParticle_m_SinTable[idx] * 0.25f;
                p->m_vecVelocity.y = CParticle_m_CosTable[idx];
                p->m_vecVelocity.x = CParticle_m_CosTable[idx] * 0.5f;
                f32 speed = sqrtf(p->m_vecVelocity.x * p->m_vecVelocity.x +
                                            p->m_vecVelocity.y * p->m_vecVelocity.y +
                                            p->m_vecVelocity.z * p->m_vecVelocity.z);
                if (speed <= 2.0f) {
                    if (nextPos.z <= 40.0f) {
                        f32 cx = TheCamera_m_matrix_pos_x - nextPos.x;
                        f32 cy = TheCamera_m_matrix_pos_y - nextPos.y;
                        f32 cz = TheCamera_m_matrix_pos_z - nextPos.z;
                        if (sqrtf(cx * cx + cy * cy + cz * cz) >= 60.0f) {
                            goto update_pos;
                        }
                    }
                    bRemove = true;
                } else {
                    bRemove = true;
                }
            } else {
            update_pos:
                nextPos.x += step.x;
                nextPos.y += step.y;
                nextPos.z += step.z;

                if (Wind > 0.0f) {
                    f32 stepLen = sqrtf(step.x * step.x + step.y * step.y + step.z * step.z);
                    if (stepLen != 0.0f) {
                        f32 r1 = RandFloat01();
                        f32 r2 = RandFloat01();
                        f32 wf = gParticle_00486D7C * pData->m_fWindFactor * ms_fTimeStep;
                        wind.x = -Wind * (r1 * 0.5f + 0.75f) * wf;
                        wind.y = -Wind * (r2 * 0.5f + 0.75f) * wf;
                        wind.z *= wf;
                        p->m_vecVelocity.x += wind.x;
                        p->m_vecVelocity.y += wind.y;
                        p->m_vecVelocity.z += wind.z;
                    }
                }

                s32 t = pData->m_Type;
                if ((t == 0x2c || t == 0x2d || t == 0x55 || t == 0x22 || t == 0x23 || t == 0x24 || t == 0x25)) {
                    GetRandomNumber();
                    if (pData->m_Type == 0x2c || pData->m_Type == 0x2d) {
                        f32 waterZ = 0.0f;
                        GetWaterLevelNoWaves(nextPos.x, nextPos.y, nextPos.z, &waterZ);
                        if (nextPos.z + p->m_fSize < waterZ) {
                            bRemove = true;
                            goto next_particle;
                        }
                        CCamera_GetLookDirection(&TheCamera);
                    }
                }

                if (p->m_nTimeWhenWillBeDestroyed < m_snTimeInMilliseconds || p->m_nAlpha == 0) {
                    bRemove = true;
                } else {
                    if (p->m_nTimeWhenColorWillBeChanged != 0) {
                        if (m_snTimeInMilliseconds < p->m_nTimeWhenColorWillBeChanged) {
                            f32 frac = 1.0f - (f32)(p->m_nTimeWhenColorWillBeChanged - m_snTimeInMilliseconds) / (f32)pData->m_ColorFadeTime;
                            s32 r = (s32)pData->m_RenderColouring.red + (s32)((f32)((s32)pData->m_FadeDestinationColor.red - (s32)pData->m_RenderColouring.red) * frac);
                            s32 g = (s32)pData->m_RenderColouring.green + (s32)((f32)((s32)pData->m_FadeDestinationColor.green - (s32)pData->m_RenderColouring.green) * frac);
                            s32 b = (s32)pData->m_RenderColouring.blue + (s32)((f32)((s32)pData->m_FadeDestinationColor.blue - (s32)pData->m_RenderColouring.blue) * frac);
                            if (r < 0) r = 0; else if (r > 255) r = 255;
                            if (g < 0) g = 0; else if (g > 255) g = 255;
                            if (b < 0) b = 0; else if (b > 255) b = 255;
                            p->m_Color.red = (u8)r;
                            p->m_Color.green = (u8)g;
                            p->m_Color.blue = (u8)b;
                        } else {
                            p->m_Color = pData->m_FadeDestinationColor;
                        }
                    }

                    if ((pData->Flags & 0x800) != 0) {
                        if (p->m_vecPosition.x < -10.0f || p->m_vecPosition.x > 650.0f ||
                            p->m_vecPosition.y < -10.0f || p->m_vecPosition.y > 458.0f) {
                            bRemove = true;
                            goto next_particle;
                        }
                    }

                    if ((pData->Flags & 8) == 0) {
                        f32 expRate = p->m_fExpansionRate;
                        f32 sz = p->m_fSize;
                        if (expRate > 0.0f) {
                            f32 wLen = sqrtf(wind.x * wind.x + wind.y * wind.y + wind.z * wind.z);
                            f32 sLen = sqrtf(step.x * step.x + step.y * step.y + step.z * step.z);
                            f32 maxLen = (wLen <= sLen) ? sLen : wLen;
                            if (pData->m_Type == 0x41 || pData->m_Type == 0x21) {
                                maxLen += maxLen;
                            }
                            if ((pData->m_Type != 0x2c && pData->m_Type != 0x2d) || sz <= 1.2f) {
                                sz = sz + maxLen * expRate + expRate;
                            } else {
                                sz = sz - (maxLen * expRate + expRate);
                                p->m_vecVelocity.z -= 0.15f;
                            }
                        } else {
                            sz += expRate;
                        }
                        if (sz < 0.0f) {
                            bRemove = true;
                            goto next_particle;
                        }
                        p->m_fSize = sz;
                    }

                    f32 fric = 1.0f;
                    switch (pData->m_nFrictionDecceleration) {
                        case 50: fric = f50; break;
                        case 80: fric = f80; break;
                        case 90: fric = f90; break;
                        case 95: fric = f95; break;
                        case 96: fric = f96; break;
                        case 99: fric = f99; break;
                        default: fric = 0.0f; break;
                    }
                    if (fric != 0.0f) {
                        p->m_vecVelocity.x *= fric;
                        p->m_vecVelocity.y *= fric;
                        p->m_vecVelocity.z *= fric;
                    }

                    f32 grav = pData->m_fGravitationalAcceleration;
                    if (grav > 0.0f) {
                        if (grav * -50.0f < p->m_vecVelocity.z) {
                            p->m_vecVelocity.z -= grav * ms_fTimeStep;
                        }
                        if ((pData->Flags & 1) != 0) {
                            if (p->m_vecPosition.z < p->m_fZGround) {
                                switch (pData->m_Type) {
                                    case 5: {
                                        bRemove = true;
                                        u32 r = GetRandomNumber();
                                        if ((r & 1) != 0) {
                                            CVectorPad spPos = p->m_vecPosition;
                                            spPos.z = p->m_fZGround + 0.05f;
                                            CVectorPad spVel;
                                            spVel.x = 0.0f; spVel.y = 0.0f; spVel.z = 0.0f;
                                            s32 spType = ((r & 0xFFFF) % 5 == 0) ? 0x24 : 0x26;
                                            CParticle_AddParticle(0.0f, spType, spPos, spVel, NULL, 0, 0, 0, 0);
                                        }
                                        break;
                                    }
                                    case 6:
                                    case 7: {
                                        bRemove = true;
                                        CVectorPad spPos = p->m_vecPosition;
                                        spPos.z += 1.0f;
                                        gParticle_00486D68++;
                                        if ((gParticle_00486D68 & 7) == 5) {
                                            u32 r = GetRandomNumber();
                                            CShadows_AddPermanentShadow(0x3dcccccd, 0, 0, 0xbdcccccd, 0x40800000, 0x3f800000, 1,
                                                         gpBloodPoolTex, &spPos, 0xff, 0xff, 0, 0, (r & 0xfff) + 2000);
                                        } else if ((gParticle_00486D68 & 7) == 2) {
                                            u32 r = GetRandomNumber();
                                            CShadows_AddPermanentShadow(0x3e4ccccd, 0, 0, 0xbe4ccccd, 0x40800000, 0x3f800000, 1,
                                                         gpBloodPoolTex, &spPos, 0xff, 0xff, 0, 0, (r & 0xfff) + 8000);
                                        }
                                        break;
                                    }
                                    case 0x22:
                                    case 0x23: {
                                        u32 r = GetRandomNumber();
                                        s32 spType = ((r & 1) == 0) ? 0x26 : 0x24;
                                        bRemove = true;
                                        CVectorPad spPos = p->m_vecPosition;
                                        spPos.z = p->m_fZGround + 0.05f;
                                        CVectorPad spVel;
                                        spVel.x = 0.0f; spVel.y = 0.0f; spVel.z = 0.0f;
                                        CParticle_AddParticle(0.0f, spType, spPos, spVel, NULL, 0, 0, 0, 0);
                                        break;
                                    }
                                    default:
                                        break;
                                }
                            }
                        } else if ((pData->Flags & 2) != 0) {
                            CVectorPad colPos;
                            u8 colPoint[16];
                            if (CWorld_ProcessVerticalLine(nextPos.z, p, &colPos, colPoint, 1, 1, 0, 0, 1) != 0 &&
                                nextPos.z <= colPos.z) {
                                nextPos.z = colPos.z;
                                if (pData->m_Type == 10) {
                                    f32 vz = p->m_vecVelocity.z;
                                    p->m_vecVelocity.z = vz * -0.4f;
                                    p->m_vecVelocity.x *= 0.8f;
                                    p->m_vecVelocity.y *= 0.8f;
                                    if (vz * -0.4f < 0.005f) {
                                        p->m_vecVelocity.z = 0.0f;
                                    }
                                }
                            }
                        } else if ((pData->Flags & 0x1000) != 0 && p->m_vecPosition.z < p->m_fZGround) {
                            if (pData->m_Type == 0x47) {
                                CVectorPad spVel, spPos;
                                spVel.x = 0.0f; spVel.y = 0.0f;
                                spVel.z = RandFloat01() * 0.03f + 0.03f;
                                spPos.x = p->m_vecPosition.x;
                                spPos.y = p->m_vecPosition.y;
                                spPos.z = p->m_fZGround + 0.05f;
                                RwRGBA zeroCol; *(u32*)&zeroCol = 0;
                                CParticle_AddParticleColor(p->m_fSize, 0x48, spPos, spVel, NULL, zeroCol, 0, 0, 0, 0);
                                bRemove = true;
                                PlayOneShotScriptObject(0x57, p, 0);
                            } else if (pData->m_Type == 0x45 || pData->m_Type == 0x46) {
                                CVectorPad spVel, spPos;
                                spVel.x = RandFloat01() * 0.04f + -0.02f;
                                spVel.y = RandFloat01() * 0.04f + -0.02f;
                                spVel.z = RandFloat01() * 0.05f + 0.05f;
                                spPos.x = p->m_vecPosition.x;
                                spPos.y = p->m_vecPosition.y;
                                spPos.z = p->m_fZGround + 0.05f;
                                RwRGBA zeroCol; *(u32*)&zeroCol = 0;
                                CParticle_AddParticleColor(p->m_fSize, 0x47, spPos, spVel, NULL, zeroCol, p->m_nRotationStep, 0, 0, 0);
                                bRemove = true;
                                PlayOneShotScriptObject(0x56, p, 0);
                            } else if (pData->m_Type == 0x48) {
                                bRemove = true;
                                goto next_particle;
                            }
                        }
                    } else if (grav < 0.0f) {
                        if (p->m_vecVelocity.z < grav * -5.0f) {
                            p->m_vecVelocity.z -= grav * ms_fTimeStep;
                        }
                    } else if ((pData->Flags & 2) != 0) {
                        CVectorPad colPos;
                        u8 colPoint[16];
                        if (CWorld_ProcessVerticalLine(nextPos.z, p, &colPos, colPoint, 1, 0, 0, 0, 1) != 0 &&
                            nextPos.z <= colPos.z) {
                            nextPos.z = colPos.z;
                            if (pData->m_Type == 0x36) {
                                CVectorPad spVel;
                                spVel.x = 0.0f; spVel.y = 0.0f; spVel.z = 0.05f;
                                bRemove = true;
                                CParticle_AddParticle(0.2f, 0x1c, nextPos, spVel, NULL, 0, 0, 0, 0);
                                goto next_particle;
                            }
                        }
                    }

                    if (p->m_nFadeToBlackTimer != 0) {
                        s32 val = (s32)p->m_nColorIntensity - (s32)p->m_nFadeToBlackTimer;
                        if (val < 0) val = 0;
                        else if (val > 255) val = 255;
                        p->m_nColorIntensity = (u8)val;
                    }
                    if (p->m_nFadeAlphaTimer != 0) {
                        s32 val = (s32)p->m_nAlpha - (s32)p->m_nFadeAlphaTimer;
                        s32 maxA = (pData->m_Type == 0x3a) ? 100 : 255;
                        if (val < 0) val = 0;
                        else if (val >= maxA) val = maxA;
                        p->m_nAlpha = (u8)val;
                        if ((val & 0xFF) == 0) {
                            bRemove = true;
                            goto next_particle;
                        }
                    }
                    if (pData->m_nAnimationSpeed != 0) {
                        if (pData->m_nAnimationSpeed < (u16)p->m_nAnimationSpeedTimer) {
                            p->m_nAnimationSpeedTimer = 0;
                            p->m_nCurrentFrame++;
                            if (p->m_nCurrentFrame > pData->m_nFinalAnimationFrame) {
                                if ((pData->Flags & 0x40) != 0) {
                                    p->m_nCurrentFrame = pData->m_nStartAnimationFrame;
                                } else {
                                    p->m_nCurrentFrame--;
                                }
                            }
                        } else {
                            p->m_nAnimationSpeedTimer++;
                        }
                    }
                    if (p->m_nRotationStep != 0) {
                        p->m_nRotation += p->m_nRotationStep;
                    }
                    p->m_vecPosition = nextPos;
                }
            }

        next_particle:
            if (bRemove) {
                ParticleFn_001ebcf0(p, prev, pData);
                if (prev == NULL) {
                    p = pData->m_pParticles;
                } else {
                    p = prev->m_pNext;
                }
            } else {
                prev = p;
                p = p->m_pNext;
            }
        }
    }
}

extern "C" void ParticleFn_001ead88() {
    gParticle_004883A0 = 1;
    s32 curTex = 0;
    RwRenderStateSet(2, 0);
    u32 prevFlags = 4;
    RwRenderStateSet(3, 1);
    RwRenderStateSet(0xb, 0);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    ParticleFn_0039ff00();

    f32 screenScale = *(f32*)(&gParticle_006F4678 + (u32)TheCamera_ActiveCam * 0x270);

    for (s32 sysIdx = 0; sysIdx < 90; sysIdx++) {
        tParticleSystemData* pData = &gParticleData[sysIdx];
        RwRaster** ppRas = pData->m_ppRaster;
        CParticle* p = pData->m_pParticles;
        gParticle_0048839C = 0;
        s32 t = pData->m_Type;
        if ((t >= 0x37 && t <= 0x38) || t == 0x21 || t == 0x39 || t == 0x42 || t == 0x43 || t == 0x41 ||
            t == 0x3d || t == 0x4b || t == 0x4c || t == 0x4d || t == 0x25 || t == 0x2d || t == 0x2c) {
            gParticle_0048839C = 1;
        }
        if (p != NULL) {
            if ((prevFlags & 0x84) != (pData->Flags & 0x84)) {
                ParticleFn_0039fde8();
                if ((pData->Flags & 4) == 0) {
                    if ((pData->Flags & 0x80) == 0) {
                        RwRenderStateSet(8, 2);
                        RwRenderStateSet(9, 2);
                    } else {
                        RwRenderStateSet(8, 5);
                        RwRenderStateSet(9, 2);
                    }
                } else {
                    RwRenderStateSet(8, 5);
                    RwRenderStateSet(9, 6);
                }
                prevFlags = pData->Flags;
            }
            if (ppRas != NULL) {
                s32 tex = *(s32*)ppRas;
                if (tex != curTex) {
                    ParticleFn_0039fde8();
                    RwRenderStateSet(1, tex);
                    curTex = tex;
                }
            }
        }

        if (sysIdx == 0x4c || sysIdx == 0x25) {
            gParticle_004864C8 = 0;
            RwRenderStateSet(4, 0);
        }

        while (p != NULL) {
            bool bDraw = (p->m_nAlpha != 0);
            s32 bufUsed = ParticleFn_00476770(&GsBuffer);
            if ((0xE6670U - bufUsed < 0x64000U) || gParticle_00486D80 != 0) {
                bDraw = false;
            }

            RwRGBA col;
            if (bDraw && pData->m_nFinalAnimationFrame != 0 && ppRas != NULL) {
                s32 tex = *(s32*)((u8*)ppRas + (u32)p->m_nCurrentFrame * 4);
                if (curTex != tex) {
                    ParticleFn_0039fde8();
                    RwRenderStateSet(1, tex);
                    curTex = tex;
                }
            }
            col = p->m_Color;

            if (bDraw && (pData->Flags & 0x400) != 0) {
                ParticleFn_0039fbf0(p->m_vecPosition.z);
                f32 sx, sy;
                if ((sysIdx >= 0x22 && sysIdx <= 0x23) || sysIdx == 0x55) {
                    sx = pData->m_vecTextureStretchX * (0.1f + 0.9f * RandFloat01()) * (f32)p->m_nCurrentFrame + 63.0f;
                    sy = pData->m_vecTextureStretchY * (0.1f + 0.9f * RandFloat01()) * (f32)p->m_nCurrentFrame;
                } else {
                    sx = pData->m_vecTextureStretchX * (0.1f + 0.9f * RandFloat01()) + 63.0f;
                    sy = pData->m_vecTextureStretchY * (0.1f + 0.9f * RandFloat01());
                }
                if (bDraw) {
                    if (p->m_nRotation != 0) {
                        ParticleFn_003a2c08(p->m_vecPosition.x, p->m_vecPosition.y,
                                     p->m_fSize * sx * screenScale,
                                     p->m_fSize * (sy + 63.0f) * screenScale,
                                     (f32)p->m_nRotation * 0.017453294f, &col,
                                     p->m_nColorIntensity, p->m_nAlpha);
                    } else {
                        ParticleFn_003a2ac0(p->m_vecPosition.x, p->m_vecPosition.y,
                                     p->m_fSize * sx * screenScale,
                                     p->m_fSize * (sy + 63.0f) * screenScale,
                                     &col, p->m_nColorIntensity, p->m_nAlpha);
                    }
                }
                bDraw = false;
            }

            CVectorPad worldPos = p->m_vecPosition;
            if (sysIdx == 0x59) {
                worldPos.z += p->m_fSize;
            }

            if (bDraw) {
                CVectorPad screenPos;
                f32 w, h;
                if (CSprite_CalcScreenCoors(&worldPos, &screenPos, &w, &h, 1) != 0) {
                    if ((pData->Flags & 0x4000) != 0) {
                        f32 dx = p->m_vecPosition.x - TheCamera_m_matrix_pos_x;
                        f32 dy = p->m_vecPosition.y - TheCamera_m_matrix_pos_y;
                        f32 dz = p->m_vecPosition.z - TheCamera_m_matrix_pos_z;
                        f32 distSq = dx * dx + dy * dy + dz * dz;
                        if (distSq <= 0.0f) {
                            dx = 1.0f;
                        } else {
                            f32 inv = 1.0f / sqrtf(distSq);
                            dx *= inv;
                            dy *= inv;
                        }
                        f32 horiz = sqrtf(dx * dx + dy * dy);
                        if (horiz > 0.001f) {
                            w *= CParticle_m_CosTable[(s32)(horiz * 1.5707964f * 162.97466f)];
                        }
                    }

                    if ((sysIdx >= 0x37 && sysIdx <= 0x38) || sysIdx == 0x21 || sysIdx == 0x39 ||
                        sysIdx == 0x42 || sysIdx == 0x43 || sysIdx == 0x41 || sysIdx == 0x3d) {
                        s32 camMode = CCamera_GetLookDirection(&TheCamera);
                        if (camMode > 0 && camMode < 3) {
                            w += pData->m_vecTextureStretchX * (RandFloat01() * 6.5f + 1.0f);
                            h += pData->m_vecTextureStretchY * (0.1f + 0.9f * RandFloat01());
                        } else {
                            w += pData->m_vecTextureStretchX * (0.1f + 0.9f * RandFloat01());
                            h += pData->m_vecTextureStretchY * (0.1f + 0.9f * RandFloat01());
                        }
                    } else if (sysIdx == 0x2f) {
                        f32 life = (f32)p->m_nTimeWhenWillBeDestroyed;
                        f32 ratio = 1.0f - (f32)(u32)(((s32)life - (s32)m_snTimeInMilliseconds) / (s32)life);
                        w += pData->m_vecTextureStretchX * ratio;
                        h += pData->m_vecTextureStretchY * ratio;
                    } else if (sysIdx == 0xb) {
                        w += pData->m_vecTextureStretchX;
                        if (w < gParticle_004AB03C) w = gParticle_004AB03C;
                        h += pData->m_vecTextureStretchY;
                        if (h < gParticle_004AB03C) h = gParticle_004AB03C;
                    } else {
                        w += pData->m_vecTextureStretchX * (0.1f + 0.9f * RandFloat01());
                        h += pData->m_vecTextureStretchY * (0.1f + 0.9f * RandFloat01());
                    }

                    if (sysIdx == 0x2f) {
                        ParticleFn_0039fbf0(p->m_vecPosition.z);
                    } else if (p->m_nRotation != 0 && sysIdx != 0x54) {
                        if (sysIdx != 0x4a || p->m_nAlpha != 0xFF) {
                            ParticleFn_003a18f0(screenPos.x, screenPos.y, screenPos.z,
                                         p->m_fSize * w * screenScale,
                                         p->m_fSize * h * screenScale,
                                         1.0f / screenPos.z,
                                         (f32)p->m_nRotation * 0.017453294f,
                                         col.red, col.green, col.blue, p->m_nColorIntensity, p->m_nAlpha);
                        }
                    } else if ((pData->Flags & 8) != 0) {
                        f32 ang = 0.0f;
                        f32 len = 0.0f;
                        if (p->m_fZGround != 0.0f) {
                            f32 dx = screenPos.x - p->m_fZGround;
                            f32 dy = screenPos.y - p->m_fExpansionRate;
                            len = sqrtf(dx * dx + dy * dy);
                            if (len == 0.0f) len = 1.0f;
                            f32 ca = dx / len;
                            if (ca < -1.0f) ca = -1.0f;
                            else if (ca > 1.0f) ca = 1.0f;
                            ang = Asin(ca);
                            if (dy < 0.0f) {
                                ang = 3.1415927f - ang;
                            }
                            f32 maxLen = sqrtf(p->m_vecVelocity.x * p->m_vecVelocity.x +
                                                         p->m_vecVelocity.y * p->m_vecVelocity.y +
                                                         p->m_vecVelocity.z * p->m_vecVelocity.z) * ms_fTimeStep * w;
                            maxLen += maxLen;
                            if (maxLen < len) len = maxLen;
                        }
                        ParticleFn_003a18f0(screenPos.x, screenPos.y, screenPos.z,
                                     p->m_fSize * w * screenScale,
                                     (p->m_fSize * h + pData->m_fTrailLengthMultiplier * len) * screenScale,
                                     1.0f / screenPos.z, ang,
                                     col.red, col.green, col.blue, p->m_nColorIntensity, p->m_nAlpha);
                        p->m_fZGround = screenPos.x;
                        p->m_fExpansionRate = screenPos.y;
                    } else if ((pData->Flags & 0x10) != 0) {
                        CVectorPad tailWorld;
                        tailWorld.x = p->m_vecPosition.x - p->m_vecVelocity.x;
                        tailWorld.y = p->m_vecPosition.y - p->m_vecVelocity.y;
                        tailWorld.z = p->m_vecPosition.z - p->m_vecVelocity.z;
                        CVectorPad tailScreen;
                        f32 tw, th;
                        if (CSprite_CalcScreenCoors(&tailWorld, &tailScreen, &tw, &th, 1) == 0) {
                            tw = 0.0f;
                            th = 0.0f;
                        } else {
                            f32 dx = screenPos.x - tailScreen.x;
                            f32 dy = screenPos.y - tailScreen.y;
                            tw = sqrtf(dx * dx + dy * dy);
                            f32 ca = dx / tw;
                            if (ca < -1.0f) ca = -1.0f;
                            else if (ca > 1.0f) ca = 1.0f;
                            th = Asin(ca);
                            if (dy < 0.0f) {
                                th = 3.1415927f - th;
                            }
                        }
                        ParticleFn_003a18f0(screenPos.x, screenPos.y, screenPos.z,
                                     p->m_fSize * w * screenScale,
                                     (p->m_fSize * h + pData->m_fTrailLengthMultiplier * tw) * screenScale,
                                     1.0f / screenPos.z, th,
                                     col.red, col.green, col.blue, p->m_nColorIntensity, p->m_nAlpha);
                    } else if ((pData->Flags & 0x100) != 0) {
                        f32 vz = p->m_vecVelocity.z * 10.0f;
                        if (vz < 0.0f) vz = -vz;
                        ParticleFn_0039ff48(screenPos.x, screenPos.y, screenPos.z,
                                     p->m_fSize * w * screenScale,
                                     (p->m_fSize + pData->m_fTrailLengthMultiplier * vz) * h * screenScale,
                                     1.0f / screenPos.z,
                                     col.red, col.green, col.blue, p->m_nColorIntensity, p->m_nAlpha);
                    } else if (sysIdx == 0x23) {
                        ParticleFn_0039ff48(screenPos.x, screenPos.y, screenPos.z,
                                     p->m_fSize * w * screenScale * 0.05f,
                                     p->m_fSize * h * screenScale,
                                     1.0f / screenPos.z,
                                     col.red, col.green, col.blue, p->m_nColorIntensity, p->m_nAlpha);
                    } else if (sysIdx == 0x59) {
                        ParticleFn_0039ff48(screenPos.x, screenPos.y, screenPos.z,
                                     w * screenScale * 0.01f,
                                     p->m_fSize * h * screenScale,
                                     1.0f / screenPos.z,
                                     col.red, col.green, col.blue, p->m_nColorIntensity, p->m_nAlpha);
                    } else {
                        ParticleFn_0039ff48(screenPos.x, screenPos.y, screenPos.z,
                                     p->m_fSize * w * screenScale,
                                     p->m_fSize * h * screenScale,
                                     1.0f / screenPos.z,
                                     col.red, col.green, col.blue, p->m_nColorIntensity, p->m_nAlpha);
                    }
                }
            }
            p = p->m_pNext;
        }

        ParticleFn_0039fde8();
        if (sysIdx == 0x4c || sysIdx == 0x25) {
            gParticle_004864C8 = 1;
            RwRenderStateSet(4, 1);
        }
    }

    RwRenderStateSet(10, 0);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    gParticle_0048839C = 0;
    gParticle_004883A0 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/particle", FUN_001e9078);
INCLUDE_ASM("asm/nonmatchings/particle", FUN_001e9c90);
INCLUDE_ASM("asm/nonmatchings/particle", FUN_001ead88);
#endif

extern "C" void ParticleFn_001ebc98(s32 type) {
    tParticleSystemData* pData = &gParticleData[type];
    CParticle* p = pData->m_pParticles;
    while (p != NULL) {
        ParticleFn_001ebcf0(p, NULL, pData);
        p = pData->m_pParticles;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void ParticleFn_001ebcf0(CParticle* pParticle, CParticle* pPrevParticle, tParticleSystemData* pPSystemData) {
    CParticle* p = pParticle;
    if (pPrevParticle != NULL) {
        pPrevParticle->m_pNext = p->m_pNext;
    } else {
        pPSystemData->m_pParticles = p->m_pNext;
    }
    p->m_pNext = gParticle_004CD318;
    gParticle_004CD318 = p;
}
#else
INCLUDE_ASM("asm/nonmatchings/particle", FUN_001ebcf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/stack frame diff only)
extern "C" void ParticleFn_001ebd28(f32 fPower, f32 fSize, const CVectorPad& vecPos) {
    RwRGBA color;
    *(u32*)&color = 0xfff0f0f0;
    if (fPower < 1.0f) {
        fPower = 1.0f;
    }
    f32 rx = RandFloat01() * 0.8f + -0.4f;
    f32 ry = RandFloat01() * 0.8f + -0.4f;
    f32 rz = RandFloat01() * 0.20000002f + 0.1f;
    CVectorPad pos = vecPos;
    s32 count = (s32)(fPower * 4.0f);
    for (s32 i = count; i > 0; i--) {
        f32 f1 = -0.02f;
        f32 f2 = 0.04f;
        CVectorPad vel;
        vel.x = f1 + (0.02f - f1) * RandFloat01();
        vel.y = f1 + (0.02f - f1) * RandFloat01();
        vel.z = f1 + (0.0f - f1) * RandFloat01();
        CParticle_AddParticleColor(fSize, 0x2a, pos, vel, NULL, color, 0, 0, 0, 0);

        f32 range = f2 - (-0.04f);
        vel.x = range * RandFloat01() + -0.04f;
        vel.y = range * RandFloat01() + -0.04f;
        vel.z = 0.07f * RandFloat01() + 0.0f;
        CParticle_AddParticleColor(fSize, 0x2a, pos, vel, NULL, color, 0, 0, 0, 0);

        vel.x = range * RandFloat01() + -0.04f;
        vel.y = range * RandFloat01() + -0.04f;
        vel.z = 0.07f * RandFloat01() + 0.0f;
        CParticle_AddParticleColor(fSize, 0x2a, pos, vel, NULL, color, 0, 0, 0, 0);

        pos.x += rx + rx;
        pos.y += ry + ry;
        pos.z += rz + rz;
    }
}

extern "C" void ParticleFn_001ec068(f32 fPower, s32 type, f32 fSize, const CVectorPad& vecPos, const CVectorPad& vecOffset) {
    RwRGBA color;
    *(u32*)&color = 0xfff0f0f0;
    if (fPower < 1.0f) {
        fPower = 1.0f;
    }
    CVectorPad pos = vecPos;
    s32 count = (s32)(fPower * 4.0f);
    for (s32 i = count; i > 0; i--) {
        f32 f1 = -0.02f;
        f32 f2 = 0.04f;
        CVectorPad vel;
        vel.x = f1 + (0.02f - f1) * RandFloat01();
        vel.y = f1 + (0.02f - f1) * RandFloat01();
        vel.z = f1 + (0.0f - f1) * RandFloat01();
        CParticle_AddParticleColor(fSize, type, pos, vel, NULL, color, 0, 0, 0, 0);

        f32 range = f2 - (-0.04f);
        vel.x = range * RandFloat01() + -0.04f;
        vel.y = range * RandFloat01() + -0.04f;
        vel.z = 0.07f * RandFloat01() + 0.0f;
        CParticle_AddParticleColor(fSize, type, pos, vel, NULL, color, 0, 0, 0, 0);

        vel.x = range * RandFloat01() + -0.04f;
        vel.y = range * RandFloat01() + -0.04f;
        vel.z = 0.07f * RandFloat01() + 0.0f;
        CParticle_AddParticleColor(fSize, type, pos, vel, NULL, color, 0, 0, 0, 0);

        pos.x += vecOffset.x;
        pos.y += vecOffset.y;
        pos.z += vecOffset.z;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/particle", FUN_001ebd28);
INCLUDE_ASM("asm/nonmatchings/particle", FUN_001ec068);
#endif

extern "C" void ParticleFn_001ec328(s32 arg0, s32 arg1) {
    if (arg1 == 0xFFFF && arg0 != 0) {
        CParticle* p = gParticle_004EFC30;
        s32 i = 749;
        do {
            i--;
            ParticleFn_001e80d0(p);
            p++;
        } while (i != -1);
    }
}

extern "C" void ParticleFn_001ec388() {
    ParticleFn_001ec328(1, 0xFFFF);
}
