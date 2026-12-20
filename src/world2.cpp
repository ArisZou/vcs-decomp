#include "common.h"
#include "lua_core.h"
#include "CVector.h"
#include "CMatrix.h"
#include "CEntity.h"
#include "CTimeCycle.h"
#include "CModelInfo.h"
#include "CBoat.h"
#include "CPed.h"
#include "CPad.h"
#include "CWorld.h"
#include "CCollision.h"
#include "CCamera.h"
#include "CObject.h"

typedef char* va_list;
#define va_start(ap, last) ((ap) = (va_list)__builtin_next_arg(last) - ((7 - __builtin_args_info(0)) * 8))
#define va_end(ap) ((void)0)

static inline f32 sqrtf_ps2(f32 x) {
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 fabsf_ps2(f32 x) {
    return x < 0.0f ? -x : x;
}

static inline f32 maxf_ps2(f32 a, f32 b) {
    f32 res;
    __asm__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

struct RwRGBAReal {
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
};

struct RwIm3DVertex {
    f32 x, y, z;
    f32 u, v;
    u32 color;
};

#define LUAL_BUFFERSIZE 1024

struct luaL_Buffer {
    char* p;                    // 0x00
    s32 lvl;                    // 0x04
    void* L;                    // 0x08
    char buffer[LUAL_BUFFERSIZE]; // 0x0C
};

struct CGenericArray {
    s32 count;      // 0x00
    void** items;   // 0x04
    void* extra;    // 0x08
};

struct CWorld2SlotLayout {
    u8 m_pad00[0x10];   // 0x00..0x0F
    u32 m_nFormat10;    // 0x10
    u32 m_nFormat14;    // 0x14
    u32 m_nFormat18;    // 0x18
    u32 m_nFormat1C;    // 0x1C
    u32 m_nFormat20;    // 0x20
    u32 m_nFormat24;    // 0x24
    u8 m_pad28[0x08];   // 0x28..0x2F
    u32 m_nStride;      // 0x30
    u8 m_pad34[0x0C];   // 0x34..0x3F
};

struct CWorld2MeshDrawDesc {
    u8* m_pPosition;    // 0x00
    u8* m_pAltCoord;    // 0x04
    u8* m_pUnk08;       // 0x08
    u8* m_pTexCoord;    // 0x0C
    u8* m_pUnk10;       // 0x10
    u8* m_pUnk14;       // 0x14
};

struct CWorld2DrawChunk {
    u32 m_nWord0;       // 0x00
    u32 m_nWord1;       // 0x04
    u32 m_nWord2;       // 0x08
    u32 m_nWord3;       // 0x0C
};

struct CWorld2TextState {
    union {
        u32 m_nColorBits; // 0x00
        struct {
            u8 m_nRed;    // 0x00
            u8 m_nGreen;  // 0x01
            u8 m_nBlue;   // 0x02
            u8 m_nFlag03; // 0x03
        };
    };
    u8 m_pad04[0x1B];     // 0x04..0x1E
    u8 m_nToggle1F;       // 0x1F
    u8 m_nToggle20;       // 0x20
    u8 m_pad21[0x2F];     // 0x21..0x4F
    u8 m_nActive;         // 0x50
};

struct RpAtomic {
    u8 m_pad00[0x14];
    void* m_pGeometry;    // 0x14
    u8 m_pad18[0x0C];     // 0x18..0x23
    void (*m_pRenderCallback)(RpAtomic*); // 0x24
};
struct RpSkin {
    u32 m_nNumBones;               // 0x00
    u8 m_pad04[8];                 // 0x04..0x0B
    CMatrix* m_pSkinToBoneMatrices; // 0x0C
};
struct RpClump {
    u8 m_pad00[0x04];             // 0x00..0x03
    RwFrame* m_pFrame;            // 0x04
};
struct RwTexture;
struct RwTexDictionary;

extern "C" {
    /* External data */
    extern u32 D_004CD104;
    extern s32 D_004CD10C;
    extern f32 D_004CD110;
    extern s32 D_004CD124;
    extern u8 D_004CD138;
    extern f32 D_004CD2A4;
    extern s32 D_004CD2E0;

    extern u32 D_004819E8;
    extern u8 D_004CB271[];
    extern f32 D_00486478;
    extern f32 D_0048647C;
    extern f32 D_00486480;
    extern f32 D_00486484;
    extern f32 D_00486488;
    extern f32 D_0048648C;
    extern f32 D_00486490;
    extern f32 D_00486494;
    extern f32 D_00486498;
    extern f32 D_0048649C;
    extern f32 D_004864A0;
    extern f32 D_004864A4;
    extern f32 D_004864A8;
    extern f32 D_004864AC;
    extern f32 D_004864B0;
    extern f32 D_004864B4;
    extern f32 D_004864B8;
    extern f32 D_004864BC;
    extern f32 D_004864C0;
    extern s32 D_004864CC;
    extern u8* D_004864D0;
    extern u8* D_004864D4;
    extern u8* D_004864D8[];
    extern s32 D_004864E4;
    extern RwRGBAReal D_004864E8;
    extern f32 D_004864F8;
    extern u32* D_00486518;
    extern s32 D_0048653C;
    extern u8* D_00486838;
    extern s32 gpWaterRaster __asm__("D_004874C8");
    extern f32 D_004878A0;
    extern s32 D_0048A154;
    extern s32 D_0048A170;
    extern s32 D_0048F048;
    extern s32 D_0048F3D0;
    extern RwRGBAReal D_004A6EE0;
    extern const char D_004A6B50[];
    extern const char D_004A6B58[];
    extern const char D_004A6B60[];
    extern const char D_004A6B80[];
    extern const char D_004A6B88[];
    extern const char D_004A6BA8[];
    extern const char D_004A6BC0[];
    extern const char D_004A6BC8[];
    extern const char D_004A6BD0[];
    extern const char D_004A6BD8[];
    extern const char D_004A6BF0[];
    extern const char D_004A6C00[];
    extern const char D_004A6C08[];
    extern const char D_004A6C10[];
    extern const char D_004A6C28[];
    extern const char D_004A6C30[];
    extern const char D_004A6C38[];
    extern const char D_004A6C40[];
    extern const char D_004A6C48[];
    extern void* D_0048FCD8;
    extern void** D_0048D36C;
    extern u8 D_004E5B00[];
    extern s32 D_004E5B30;
    extern u8 D_006EDCA0[];
    extern u16 KeepWaterOutIndices[] __asm__("D_004E5B40");
    extern RwIm3DVertex KeepWaterOutVertices[] __asm__("D_004E5B50");
    extern RwRGBAReal D_004E5BB8;
    extern RwRGBAReal D_004E5BC8;
    extern RwRGBAReal D_004E5BD8;
    extern RwRGBAReal D_004E5BE8;
    extern RwRGBAReal D_004E5BF8;
    extern s32 D_004E5C08;
    extern s32 D_004E5C10[];
    extern CWorld2TextState D_004E5C20;
    extern u8 D_00520D60[];
    extern f32 D_006F3F20;
    extern f32 D_006F4500;
    extern f32 D_006F4504;
    extern u16 D_006F4520;
    extern u8 D_006F4540[];
    extern f32 D_006F4CA0;
    extern s32 D_006F4D10;
    extern CVector D_00711730;
    extern void* PTR_LAB_004a6d10[];

    /* External functions */
    void* FUN_00130dc8(void*);
    void* FUN_00131380(s32);
    s32 FUN_0010a700(void*, const char* (*)(void*, void*, u32*), void*, const char*);
    s32 FUN_0032c890(const char*, const char*, s32);
    s32 FUN_0032ca40(s32);
    u32 FUN_0032ca98(void*, s32, s32, s32);
    u32 FUN_0032cc08(s32, u32, s32);
    s32 FUN_0032cd08(s32);
    void FUN_003e5ff8(void*, u8);
    void FUN_003e5fa8(void*);
    void FUN_003f3398(void*);
    void FUN_003f3790(void*);
    void* FUN_001778a8(void*);
    void RwV3dTransformPoints(CVector* dst, const CVectorPad* src, s32 numPoints, const CMatrix* matrix) __asm__("FUN_00175280");
    s32 RpSkinGetNumBones(RpSkin* skin) __asm__("FUN_0024e668");
    void FUN_00133258(void*, s16);
    void FUN_001337c8(void);
    void FUN_00174a90(void*, s32);
    void FUN_00175198(s32, s32);
    void FUN_00177c98(void*);
    void FUN_0018ece8(void*, void*, void*);
    void FUN_002fd838(void);
    void FUN_002fd668(void);
    void FUN_0018f8f8(void*);
    void FUN_0018fa50(void*, s32);
    s32 FUN_00197908(f32 radius, const CVectorPad* pos, CEntity* ignore,
                     s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
    RwObject* GetFirstObject(RwFrame* frame) __asm__("FUN_0019b298");
    void FUN_0019c1e8(void);
    void func_0019C1E8(void);
    RwObject* GetBoatAtomicObjectCB(RwObject* object, void* data) __asm__("func_001337C8");
    RwObject* BoatWingObjectCB(RwObject* object, void* data) __asm__("func_0019C1E8");
    void FUN_001b4688(void*);
    void* FUN_001b46b0(void);
    void FUN_001b47a0(void*, void*, void*);
    void FUN_001b48d8(void*, void*, s32);
    void FUN_001b4918(f32, void*, void*, s32);
    void* FUN_001b50b0(void*);
    u32 FUN_001ce738(f32, f32, void*, s32, s32);
    void FUN_001cece8(u32, u32, u32, u32, s32, s32);
    void FUN_001ced88(u32, u8, u8, u8);
    void FUN_001d7940(f32, void*, void*, s32, s32, s32, s32);
    void FUN_001e9040(f32, s32, void*, void*, s32, void*, s32, s32, s32);
    void FUN_001e9078(f32, s32, void*, void*, s32, void*, s32, s32, s32);
    void FUN_001f3060(void*);
    s32 FUN_001fbbf0(void*, void*);
    s32 FUN_0020c320(void*);
    void FUN_00219418(void*, u32);
    void* FUN_00219438(void*);
    u32 FUN_00224fd0(s32, u32, u32, u32);
    u32 FUN_00225148(f32, s32, u32, u32, s32);
    void FUN_00228f38(f32, s32, void*, void*, s32, void*, s32);
    u8* FUN_0022c010(void*, s32);
    void FUN_0022c068(f32, void*);
    void FUN_002379e0(void*, s32);
    void FUN_00237c30(void*);
    void* FUN_0024a2d0(void);
    void* FUN_0024a430(void);
    void* FUN_0024a4d0(void);
    u32 FUN_0024ebb0(void*);
    void FUN_002c01f8(void*, void*, void*);
    void FUN_002c04c8(void*);
    void* FUN_00265880(void);
    s32 FUN_0026ee50(f32, f32, f32, f32*, s32);
    void FUN_00283908(void*, s16, u32);
    void FUN_002839d0(f32, f32, f32, void*, s32, s32);
    void* FUN_002852a8(s32);
    s32 FUN_002852c0(void*);
    s32 FUN_00285460(void*);
    s32 FUN_00285f20(void*);
    s32 FUN_00285f40(void*);
    s32 FUN_00285fa0(void*);
    s32 FUN_00286030(void*);
    s32 FUN_002861d0(void*);
    f32 FUN_0028b270(void);
    void FUN_002aa058(void*);
    u32 FUN_002af108(s32);
    void* FUN_002bd148(s32);
    void FUN_002c0ce8(CWeapon*, s32, s32);
    void FUN_002c3e48(CWeapon*, void*, CVectorPad*, void*, void*, void*);
    void FUN_002c5ab0(f32, void*, CVectorPad*, CVectorPad*);
    void FUN_002cf4a8(void*);
    void FUN_002cf868(void*);
    void FUN_002cfdf8(void*);
    void FUN_002e1140(void*, void*, s32, void*, s32, s32, s32, s32);
    void FUN_002e56d8(s32, s32);
    void FUN_002f40b0(void*, void*);
    void FUN_002fa458(f32, f32, void*, u32, s32);
    s32 FUN_002fbfa8(void*, s32, u32, s32);
    void FUN_002fc1f0(void);
    void FUN_002fc2e8(s32, void*, s32);
    void FUN_00300818(void*, void*, s16, s32);
    void FUN_003021c0(void*);
    void FUN_00303800(CVectorPad* out, CBoat* boat, s32 component, s32 unk);
    void FUN_00307550(void*, void*);
    s32 FUN_0030c984(f32);
    u32 FUN_00346898(void*, s32);
    void FUN_00346a10(void*, void*, void*);
    void FUN_00347d20(f32, f32, f32, void*);
    void FUN_00347e78(f32, f32, f32, f32, f32, f32, void*);
    void FUN_00348988(void*);
    void FUN_00356288(f32, f32, f32, void*);
    void FUN_003562c0(void*, void*);
    void FUN_0035aeb8(u16*, void*);
    void FUN_00369178(f32);
    s32 FUN_0036a090(f32, void*, void*, void*, void*, u32);
    void FUN_0036ebd8(s32, s32);
    f32 FUN_0036f130(void*);
    void FUN_00376a28(f32, f32, f32, f32, void*);
    void FUN_0038a118(void*, s32);
    void FUN_00395190(u32, void*, void*);
    void FUN_0039cd88(f32, f32, f32, f32, f32*);
    s32 FUN_0039e3f8(s32, s32);
    void FUN_0039ec18(void*);
    void FUN_0039fb38(s32, void*);
    void FUN_003a60c8(f32, void*);
    void FUN_003c2b88(void*, s32);
    void FUN_003c3e58(void*);
    s32 FUN_003c42c0(void*);
    s32 FUN_003e6938(void*);
    void FUN_003e86d0(void*);
    void FUN_003e9568(void*, void*);
    void FUN_003e9e38(void*);
    void FUN_003ea0e0(void*, s32);
    void FUN_003ea6c8(f32, f32, f32, f32, void*, s32);
    void FUN_003eee30(void*, void*, s32);
    void FUN_003eee68(void*);
    void FUN_003ef900(void*);
    void FUN_003f0a58(void*, s32, u8, void*, s32);
    void FUN_003f2380(f32, void*, s32, s32);
    void FUN_003f29d8(f32, void*, void*, void*);
    void FUN_003f3718(void*, s32);
    void* FUN_003f3968(void*, s32);
    void FUN_00403820(void*, s32);
    u32 FUN_00408058(void);
    f32 FUN_004080b8(void);
    s32 FUN_0040d478(void);
    void FUN_0040f428(u32, u8, void*);
    void FUN_0040f4b8(u32, s32, u32, u32, u32);
    void FUN_0040f530(u32, u32, u32, u32);
    void FUN_0040f5a0(u32, u32, u32, u32);
    void FUN_00428c48(void*);
    void FUN_004380e0(void*);
    s64 FUN_00443bc8(u32, s32);
    f32 FUN_0044a0e0(f32);
    f32 FUN_0044a2d0(f32);
    f32 FUN_0044a648(f32, f32);
    f32 FUN_0044a8e8(f32, f32);
    f32 FUN_0044aa28(f32, f32);
    void FUN_0045cfb8(void*, s32, s32);
    void FUN_0045ce10(void*, const void*, u32);
    void FUN_0045e398(void*, const char*, ...);
    void FUN_004037e8(void*);
    void FUN_00460530(void (*)(void));
    void FUN_002f7090(void*);
    void FUN_00317ce8(void*);
    void FUN_0046fe00(void);
    void FUN_0046ffa8(void);
    void FUN_00470fa8(void);
    void FUN_00472688(f32, f32, f32, void*);

    /* Lua auxlib helpers */
    const char* FUN_001099a0(void*, s32);
    s32 FUN_00109970(void*, s32);
    s32 FUN_00109610(void*, s32);
    s32 luaL_typerror(void*, s32, const char*) __asm__("FUN_00199d68");
    s32 luaL_argerror(void*, s32, const char*) __asm__("FUN_00199ca0");
    void luaL_where(void*, s32) __asm__("FUN_00199e30");
    s32 luaL_findstring(const char*, const char* const*) __asm__("FUN_00199f38");
    const char* FUN_0019a218(void*, s32, u32*);
    s32 FUN_0019a658(void*, s32);
    s32 errfile(void*, s32) __asm__("FUN_0019ad28");
    s32 luaL_error(void*, const char*, ...) __asm__("FUN_00199ea8");
    const char* FUN_00109fe8(void*, const char*, ...);
    void FUN_00109e80(void*, f32);
    void FUN_00109ea0(void*, const char*, s32);
    f32 FUN_00109b90(void*, s32);
    s32 FUN_00109a20(void*, s32);
    void FUN_00109788(void*, s32);
    void FUN_00109860(void*, s32);
    void FUN_001097f0(void*, s32);
    s32 FUN_00109770(void*);
    void FUN_00109928(void*, s32);
    void* FUN_00109d48(void*, s32);
    void FUN_00109f80(void*, const char*, va_list);
    void FUN_00109f28(void*, const char*);
    const char* FUN_00109c38(void*, s32);
    s32 FUN_0010a300(void*, s32);
    void FUN_0010a190(void*, s32);
    void FUN_0010a1e0(void*, s32);
    void FUN_0010a228(void*, s32, s32);
    void FUN_0010a288(void*);
    void FUN_0010a400(void*, s32);
    void FUN_0010a068(void*, void*, s32);
    void FUN_0010a448(void*, s32);
    void FUN_0010a4b0(void*, s32, s32);
    void FUN_0010a520(void*, s32);
    void FUN_0010a620(void*, s32, s32);
    s32 FUN_0010a848(void*);
    u32 FUN_00109cd0(void*, s32);
    s32 FUN_002dc048(void*, s32, lua_Debug*);
    s32 FUN_002dc5d0(void*, const char*, lua_Debug*);
    s32 FUN_0045d41c(const char*, const char*);
    s32* FUN_0045cc80(void);
    const char* FUN_00461c10(s32);
    void FUN_003e5fd0(void*, s32);
    void FUN_003e66f8(void*, s32);
    void FUN_003e6910(void*);
    s32 FUN_0010a668(void*, s32, s32, s32);
    u32 FUN_0045d680(const char*);
    void FUN_0019b070(void*, const char*, u32, const char*);
    RwFrame* GetAnimHierarchyFromClumpCB(RwFrame* frame, void* data) __asm__("FUN_0019b4a8");
    RpHAnimHierarchy* RpHAnimFrameGetHierarchy(RwFrame* frame) __asm__("FUN_0024eb98");
    CMatrix* RpSkinGetSkinToBoneMatrices(RpSkin* skin) __asm__("FUN_0024eb90");
    RwFrame* RwFrameForAllChildren(RwFrame* frame, RwFrame* (*callback)(RwFrame*, void*), void* data) __asm__("FUN_001b4618");
    void* FUN_002bd178(s32);
    void FUN_001072b8(void*, void*);

    /* Target functions in this batch */
    s32 luaL_newmetatable(void*, const char*) __asm__("FUN_00199fa8");
    void luaL_getmetatable(void*, const char*) __asm__("FUN_0019a058");
    void* luaL_checkudata(void*, s32, const char*) __asm__("FUN_0019a088");
    const char* luaL_optlstring(void*, s32, const char*, u32*) __asm__("FUN_0019a290");
    s32 luaL_getmetafield(void*, s32, const char*) __asm__("FUN_0019a3e8");
    struct luaL_reg {
        const char* name;
        void* func;
    };
    s32 luaL_callmeta(void*, s32, const char*) __asm__("FUN_0019a468");
    void luaL_openlib(void*, const char*, const luaL_reg*, s32) __asm__("FUN_0019a4f8");
    void getsizes(void*) __asm__("FUN_0019a6c8");
    void luaL_setn(void*, s32, s32) __asm__("FUN_0019a788");
    s32 luaL_getn(void*, s32) __asm__("FUN_0019a890");
    char* FUN_0019aad0(luaL_Buffer*);
    void luaL_addlstring(luaL_Buffer*, const char*, u32) __asm__("FUN_0019ab08");
    void luaL_addvalue(luaL_Buffer*) __asm__("FUN_0019abd8");
    void tag_error(void*, s32, s32) __asm__("FUN_00199de8");
    void FUN_0019a178(void*, s32, s32);
    void FUN_0019a1c8(void*, s32);
    f32 FUN_0019a318(void*, s32);
    f32 luaL_optnumber(void*, s32, f32) __asm__("FUN_0019a390");
    bool emptybuffer(luaL_Buffer*) __asm__("FUN_0019a9a0");
    void CBoat_Destruct(CBoat* self, s32 flags) __asm__("FUN_0019c548");
    void FUN_0019a128(void*, s32, const char*);
    void lua_dostring(void*, const char*) __asm__("FUN_0019b0a0");
    RpHAnimHierarchy* GetAnimHierarchyFromClump(RpClump* clump) __asm__("FUN_0019b500");
    CGenericArray* FUN_0019c180(CGenericArray*, s32, void*);
    s32 TestLineIntersection(f32 radius, f32 maxT,
                             const CVectorPad* originA, const CVectorPad* dirA,
                             const CVectorPad* originB, const CVectorPad* dirB,
                             s32 twoD, f32* outT, CVectorPad* outPos) __asm__("FUN_0019b920");
    s32 BuildMeshDrawPackets(CWorld2MeshDrawDesc* desc, u32 count, u32 mask,
                             CWorld2SlotLayout* layout) __asm__("FUN_0019bd10");
    u16* func_001A7778(u16*, u8*, s32*, s32*);
    u16* func_001A7930(u16*);

    /* Forward declarations for functions in this unit */
    void FUN_0019aca8(void*, luaL_Buffer*);
    s32 luaL_loadfile(void*, const char*) __asm__("FUN_0019ada8");
    s32 luaL_loadbuffer(void*, const char*, u32, const char*) __asm__("FUN_0019af28");
    void callalert(void*, s32) __asm__("FUN_0019af58");
    void World2MatrixCleanup(void) __asm__("FUN_0019b0f0");
    void Init2DRenderState(void) __asm__("FUN_0019b118");
    u32 GetFirstAtomic(void*) __asm__("FUN_0019b258");
    RpHAnimHierarchy* GetAnimHierarchyFromSkinClump(RpClump* clump) __asm__("FUN_0019b478");
    s32 aux_do(void*, s32) __asm__("FUN_0019b018");
    RwTexture* GetFirstTexture(RwTexDictionary* txd) __asm__("FUN_0019b2e8");
    RpAtomic* GetAnimHierarchyCallback(RpAtomic* atomic, void* data) __asm__("FUN_0019b448");
    bool IsClumpSkinned(RpClump* clump) __asm__("FUN_0019b320");
    RpHAnimAnimation* HAnimAnimationCreateForHierarchy(RpHAnimHierarchy* hierarchy) __asm__("FUN_0019b358");
    RwObject* GetFirstObjectCallback(RwObject* object, void* data) __asm__("func_0019B288");
    RwFrame* RwFrameForAllObjects(RwFrame* frame, RwObject* (*callback)(RwObject*, void*), void* data) __asm__("FUN_001b47a0");
    RwTexture* GetFirstTextureCallback(RwTexture* texture, void* data) __asm__("func_0019B2C8 + 0x10");
    RwTexDictionary* RwTexDictionaryForAllTextures(RwTexDictionary* txd, RwTexture* (*callback)(RwTexture*, void*), void* data) __asm__("FUN_00346a10");
    RpSkin* RpSkinGeometryGetSkin(void* geometry) __asm__("FUN_0024e650");
    RpHAnimAnimation* RpHAnimAnimationCreate(s32 typeID, s32 numFrames, s32 flags, f32 duration) __asm__("FUN_0024e7b8");
    RpHAnimHierarchy* RpSkinAtomicGetHAnimHierarchy(RpAtomic* atomic) __asm__("FUN_0024ebb0");
    RpClump* RpClumpForAllAtomics(RpClump* clump, RpAtomic* (*callback)(RpAtomic*, void*), void* data) __asm__("FUN_002c01f8");
    void CopySkinToBoneMatrix(CMatrix* out, RpSkin* skin, s32 index) __asm__("FUN_0019b550");
    void GetInvertedSkinToBoneMatrix(CMatrix* out, RpSkin* skin, s32 index) __asm__("FUN_0019b5b0");
    void* FUN_0019c1d0(void*, s32);
    bool emptybuffer(luaL_Buffer*) __asm__("FUN_0019a9a0");
    void adjuststack(luaL_Buffer*) __asm__("FUN_0019aa08");
    void FUN_0010a8c0(void*, s32);
    CMatrix* RwMatrixInvert(CMatrix* out, const CMatrix* in) __asm__("FUN_002c0bd8");
    void SkinGetBonePositionsToTable(RpClump* clump, CVector* boneTable) __asm__("FUN_0019b5e8");
    CVectorPad* ClipSegmentToArea(CVectorPad* out, const CVectorPad* start, const CVectorPad* end,
                                  const f32* areaMin, const f32* areaMax) __asm__("FUN_0019b718");
    void* FUN_0024e7b8(s32, s32, s32, f32);
    void FUN_003e6998(void*, u32);
    const char* func_0019AF00(void*, void*, u32*);
    const char* func_0019ACC8(void*, void*, u32*) __asm__("func_0019ACC0 + 0x8");
    s32 func_0019B248(void*, u32*);
    s32 func_0019B288(void*, u32*);
    void func_0019B2D8(void) __asm__("func_0019B2C8 + 0x10");
    void FUN_0019ecc8(void* boat);
    void FUN_0019f728(void* boat, u8 padNum);
    void FUN_0019fda0(void* boat);
    void FUN_001a3150(void* boat, s32 flag);
    void FUN_001a3498(CBoat* boat, const CVectorPad* pos);
    void FUN_001a3650(CBoat* boat);
    void FUN_001a3ac8(CBoat* boat, CEntity* culprit);
    void FUN_001a4548(CBoat* boat, CPed* ped, s32 door);
    void FUN_001a4b20(void* boat);
    void FUN_001a4c50(CBoat* boat);
    s32 FUN_001a5068(CBoat* boat, s32 door, CVectorPad* offset);
    void FUN_001a5648(f32 damage, CBoat* boat);
    void FUN_001a6258(f32* col);
    void FUN_001a6310(void);
    void FUN_001a6920(void);
    void FUN_001a6b30(f32 val);
    void FUN_001a6b80(f32 r, f32 g, f32 b, f32* dir);
    void FUN_001a6ce0(void);
    void FUN_001a6d28(f32 mult);
    void FUN_001a6df0(void);
    void FUN_001a6ed0(void);
    void FUN_001a6f50(void);
    void FUN_001a6f60(void);
    void FUN_001a6f78(void);
    void FUN_001a6fb0(void);
    void FUN_001a7000(void);
    void FUN_001a7038(void);
    void FUN_001a70b0(u8* light, void* unused);
    void FUN_001a7260(u8* light, u8 idx, void* unused);
    void FUN_001a73e0(u8* atomic, void* param2);
    void FUN_001a7660(const char* src, u16* dst);
    u16* FUN_001a7690(u16* dst, u16* src);
    u16* FUN_001a76f8(u16* dst, u16* src);
    u16* FUN_001a7728(u16* dst, u16* src);
}

/* Stock Lua 5.0 lauxlib (non-Rockstar library — kept as INCLUDE_ASM per AGENTS.md) */
#ifdef NON_MATCHING
// luaL_argerror (Lua 5.0 lauxlib)
s32 luaL_argerror(void* L, s32 narg, const char* extramsg) {
    lua_Debug ar;
    FUN_002dc048(L, 0, &ar);
    FUN_002dc5d0(L, D_004A6B50, &ar);
    if (FUN_0045d41c(ar.namewhat, D_004A6B58) == 0) {
        narg--;
        if (narg == 0) {
            return luaL_error(L, D_004A6B60, ar.name, extramsg);
        }
    }
    if (ar.name == NULL) {
        ar.name = D_004A6B80;
    }
    return luaL_error(L, D_004A6B88, narg, ar.name, extramsg);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199ca0);
#endif
#ifdef NON_MATCHING
// luaL_typerror (Lua 5.0 lauxlib)
s32 luaL_typerror(void* L, s32 narg, const char* tname) {
    s32 type = FUN_00109970(L, narg);
    const char* got = FUN_001099a0(L, type);
    const char* msg = FUN_00109fe8(L, D_004A6BA8, tname, got);
    return luaL_argerror(L, narg, msg);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199d68);
#endif
#ifdef NON_MATCHING
// tag_error (Lua 5.0 lauxlib)
void tag_error(void* L, s32 narg, s32 tag) {
    const char* tname = FUN_001099a0(L, tag);
    luaL_typerror(L, narg, tname);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199de8);
#endif
#ifdef NON_MATCHING
// luaL_where (Lua 5.0 lauxlib)
void luaL_where(void* L, s32 level) {
    lua_Debug ar;
    if (FUN_002dc048(L, level, &ar) != 0) {
        FUN_002dc5d0(L, D_004A6BC0, &ar);
        if (ar.currentline > 0) {
            FUN_00109fe8(L, D_004A6BC8, ar.short_src, ar.currentline);
            return;
        }
    }
    FUN_00109ea0(L, D_004A6BD0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199e30);
#endif
#ifdef NON_MATCHING
// luaL_error (Lua 5.0 lauxlib)
s32 luaL_error(void* L, const char* fmt, ...) {
    va_list argp;
    va_start(argp, fmt);
    luaL_where(L, 1);
    FUN_00109f80(L, fmt, argp);
    va_end(argp);
    FUN_0010a8c0(L, 2);
    return FUN_0010a848(L);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199ea8);
#endif
#ifdef NON_MATCHING
// luaL_findstring (Lua 5.0 lauxlib)
s32 luaL_findstring(const char* name, const char* const* list) {
    for (s32 i = 0; list[i] != 0; i++) {
        if (FUN_0045d41c(list[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199f38);
#endif
#ifdef NON_MATCHING
// luaL_newmetatable (Lua 5.0 lauxlib)
s32 luaL_newmetatable(void* L, const char* tname) {
    FUN_00109f28(L, tname);
    FUN_0010a1e0(L, LUA_REGISTRYINDEX);
    if (FUN_00109970(L, -1) != LUA_TNIL) {
        return 0;
    }
    FUN_00109788(L, -2);
    FUN_0010a288(L);
    FUN_00109f28(L, tname);
    FUN_00109928(L, -2);
    FUN_0010a448(L, LUA_REGISTRYINDEX);
    FUN_00109928(L, -1);
    FUN_00109f28(L, tname);
    FUN_0010a448(L, LUA_REGISTRYINDEX);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199fa8);
#endif
#ifdef NON_MATCHING
// luaL_getmetatable (Lua 5.0 lauxlib)
void luaL_getmetatable(void* L, const char* tname) {
    FUN_00109f28(L, tname);
    FUN_0010a1e0(L, -10000);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a058);
#endif
#ifdef NON_MATCHING
// luaL_checkudata (Lua 5.0 lauxlib)
void* luaL_checkudata(void* L, s32 ud, const char* tname) {
    if (!FUN_0010a300(L, ud)) {
        return NULL;
    }
    FUN_0010a1e0(L, LUA_REGISTRYINDEX);
    const char* tn = FUN_00109c38(L, -1);
    if (tn != NULL && FUN_0045d41c(tn, tname) == 0) {
        FUN_00109788(L, -2);
        return FUN_00109d48(L, ud);
    }
    FUN_00109788(L, -2);
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a088);
#endif
#ifdef NON_MATCHING
// luaL_checkstack error path
void FUN_0019a128(void* L, s32 size, const char* msg) {
    if (FUN_00109610(L, size) == 0) {
        luaL_error(L, D_004A6BD8, msg);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a128);
#endif
#ifdef NON_MATCHING
// luaL_checktype
void FUN_0019a178(void* L, s32 narg, s32 tag) {
    if (FUN_00109970(L, narg) != tag) {
        tag_error(L, narg, tag);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a178);
#endif
#ifdef NON_MATCHING
// luaL_checkany
void FUN_0019a1c8(void* L, s32 narg) {
    if (FUN_00109970(L, narg) == -1) {
        luaL_argerror(L, narg, D_004A6BF0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a1c8);
#endif
#ifdef NON_MATCHING
// luaL_checklstring (Lua 5.0 lauxlib)
const char* FUN_0019a218(void* L, s32 narg, u32* len) {
    const char* s = FUN_00109c38(L, narg);
    if (s == NULL) {
        tag_error(L, narg, LUA_TSTRING);
    }
    if (len != NULL) {
        *len = FUN_00109cd0(L, narg);
    }
    return s;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a218);
#endif
#ifdef NON_MATCHING
// luaL_optlstring (Lua 5.0 lauxlib)
const char* luaL_optlstring(void* L, s32 narg, const char* def, u32* len) {
    if (FUN_00109970(L, narg) < 1) {
        if (len != NULL) {
            if (def == NULL) {
                *len = 0;
            } else {
                *len = FUN_0045d680(def);
            }
        }
        return def;
    }
    return FUN_0019a218(L, narg, len);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a290);
#endif
#ifdef NON_MATCHING
// luaL_checknumber (Lua 5.0 lauxlib)
f32 FUN_0019a318(void* L, s32 narg) {
    f32 d = FUN_00109b90(L, narg);
    if (d == 0.0f && FUN_00109a20(L, narg) == 0) {
        tag_error(L, narg, LUA_TNUMBER);
    }
    return d;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a318);
#endif
#ifdef NON_MATCHING
// luaL_optnumber
f32 luaL_optnumber(void* L, s32 narg, f32 def) {
    if (FUN_00109970(L, narg) > 0) {
        return FUN_0019a318(L, narg);
    }
    return def;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a390);
#endif
#ifdef NON_MATCHING
// luaL_getmetafield (Lua 5.0 lauxlib)
s32 luaL_getmetafield(void* L, s32 obj, const char* event) {
    if (!FUN_0010a300(L, obj)) {
        return 0;
    }
    FUN_00109f28(L, event);
    FUN_0010a1e0(L, -2);
    if (FUN_00109970(L, -1) == LUA_TNIL) {
        FUN_00109788(L, -3);
        return 0;
    }
    FUN_001097f0(L, -2);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a3e8);
#endif
#ifdef NON_MATCHING
// luaL_callmeta (Lua 5.0 lauxlib)
s32 luaL_callmeta(void* L, s32 obj, const char* event) {
    if (static_cast<u32>(obj + 9999) < 10000) {
        obj = FUN_00109770(L) + obj + 1;
    }
    if (!luaL_getmetafield(L, obj, event)) {
        return 0;
    }
    FUN_00109928(L, obj);
    FUN_0010a620(L, 1, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a468);
#endif
#ifdef NON_MATCHING
// luaL_openlib (Lua 5.0 lauxlib)
void luaL_openlib(void* L, const char* libname, const luaL_reg* l, s32 nup) {
    if (libname != NULL) {
        FUN_00109f28(L, libname);
        FUN_0010a190(L, LUA_GLOBALSINDEX);
        if (FUN_00109970(L, -1) == LUA_TNIL) {
            FUN_00109788(L, -2);
            FUN_0010a288(L);
            FUN_00109f28(L, libname);
            FUN_00109928(L, -2);
            FUN_0010a400(L, LUA_GLOBALSINDEX);
        }
        FUN_00109860(L, -(nup + 1));
    }
    for (; l->name != NULL; l++) {
        FUN_00109f28(L, l->name);
        for (s32 i = 0; i < nup; i++) {
            FUN_00109928(L, -(nup + 1));
        }
        FUN_0010a068(L, l->func, nup);
        FUN_0010a400(L, -(nup + 3));
    }
    FUN_00109788(L, -1 - nup);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a4f8);
#endif
#ifdef NON_MATCHING
// checkint (Lua 5.0 lauxlib)
s32 FUN_0019a658(void* L, s32 topop) {
    s32 n = (s32)FUN_00109b90(L, -1);
    if (n == 0 && FUN_00109a20(L, -1) == 0) {
        n = -1;
    }
    FUN_00109788(L, ~topop);
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a658);
#endif
#ifdef NON_MATCHING
// getsizes (Lua 5.0 lauxlib)
void getsizes(void* L) {
    FUN_0010a228(L, LUA_REGISTRYINDEX, 2);
    if (FUN_00109970(L, -1) == LUA_TNIL) {
        FUN_00109788(L, -2);
        FUN_0010a288(L);
        FUN_00109928(L, -1);
        FUN_0010a520(L, -2);
        FUN_00109ea0(L, D_004A6C00, 6);
        FUN_00109ea0(L, D_004A6C08, 1);
        FUN_0010a448(L, -3);
        FUN_00109928(L, -1);
        FUN_0010a4b0(L, LUA_REGISTRYINDEX, 2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a6c8);
#endif
#ifdef NON_MATCHING
// luaL_setn (Lua 5.0 lauxlib)
void luaL_setn(void* L, s32 t, s32 n) {
    t = (t > 0 || t <= LUA_REGISTRYINDEX) ? t : FUN_00109770(L) + t + 1;
    FUN_00109ea0(L, D_004A6B50, 1);
    FUN_0010a1e0(L, t);
    if (FUN_0019a658(L, 1) >= 0) {
        FUN_00109ea0(L, D_004A6B50, 1);
        FUN_00109e80(L, static_cast<f32>(n));
        FUN_0010a448(L, t);
    } else {
        getsizes(L);
        FUN_00109928(L, t);
        FUN_00109e80(L, static_cast<f32>(n));
        FUN_0010a448(L, -3);
        FUN_00109788(L, -2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a788);
#endif
#ifdef NON_MATCHING
// luaL_getn (Lua 5.0 lauxlib)
s32 luaL_getn(void* L, s32 t) {
    s32 n;
    t = (t > 0 || t <= LUA_REGISTRYINDEX) ? t : FUN_00109770(L) + t + 1;
    FUN_00109ea0(L, D_004A6B50, 1);
    FUN_0010a1e0(L, t);
    n = FUN_0019a658(L, 1);
    if (n >= 0) {
        return n;
    }
    getsizes(L);
    FUN_00109928(L, t);
    FUN_0010a1e0(L, -2);
    n = FUN_0019a658(L, 2);
    if (n >= 0) {
        return n;
    }
    for (n = 1; ; n++) {
        FUN_0010a228(L, t, n);
        if (FUN_00109970(L, -1) == LUA_TNIL) {
            break;
        }
        FUN_00109788(L, -2);
    }
    FUN_00109788(L, -2);
    return n - 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a890);
#endif
#ifdef NON_MATCHING
// luaL_Buffer emptybuffer
bool emptybuffer(luaL_Buffer* B) {
    s32 len = static_cast<s32>(B->p - B->buffer);
    if (len == 0) {
        return false;
    }
    FUN_00109ea0(B->L, B->buffer, len);
    B->p = B->buffer;
    B->lvl++;
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a9a0);
#endif
#ifdef NON_MATCHING
// luaL_Buffer adjuststack (Lua 5.0 lauxlib)
void adjuststack(luaL_Buffer* B) {
    if (B->lvl > 1) {
        void* L = B->L;
        s32 toget = 1;
        u32 toplen = FUN_00109cd0(L, -1);
        s32 next;
        do {
            next = toget + 1;
            u32 len = FUN_00109cd0(L, -next);
            if (B->lvl - toget + 1 < 10 && toplen <= len) {
                break;
            }
            toplen += len;
            toget = next;
        } while (next < B->lvl);
        FUN_0010a8c0(L, toget);
        B->lvl = B->lvl - toget + 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aa08);
#endif
#ifdef NON_MATCHING
char* FUN_0019aad0(luaL_Buffer* B) {
    if (emptybuffer(B)) {
        adjuststack(B);
    }
    return B->buffer;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aad0);
#endif
#ifdef NON_MATCHING
// luaL_addlstring (Lua 5.0 lauxlib)
void luaL_addlstring(luaL_Buffer* B, const char* s, u32 l) {
    while (l--) {
        if (B->p >= B->buffer + LUAL_BUFFERSIZE) {
            FUN_0019aad0(B);
        }
        *B->p++ = *s++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ab08);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019AB98);
#ifdef NON_MATCHING
void FUN_0019aba0(luaL_Buffer* B) {
    emptybuffer(B);
    FUN_0010a8c0(B->L, B->lvl);
    B->lvl = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aba0);
#endif
#ifdef NON_MATCHING
// luaL_addvalue (Lua 5.0 lauxlib)
void luaL_addvalue(luaL_Buffer* B) {
    void* L = B->L;
    u32 vl = FUN_00109cd0(L, -1);
    u32 buffree = static_cast<u32>(LUAL_BUFFERSIZE - (B->p - B->buffer));
    if (vl <= buffree) {
        FUN_0045ce10(B->p, FUN_00109c38(L, -1), vl);
        B->p += vl;
        FUN_00109788(L, -2);
    } else {
        if (emptybuffer(B)) {
            FUN_00109860(L, -2);
        }
        B->lvl++;
        adjuststack(B);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019abd8);
#endif
#ifdef NON_MATCHING
// luaL_buffinit
void FUN_0019aca8(void* L, luaL_Buffer* B) {
    B->L = L;
    B->p = B->buffer;
    B->lvl = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aca8);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019ACC0);
#ifdef NON_MATCHING
// errfile (Lua 5.0 lauxlib)
s32 errfile(void* L, s32 fnameindex) {
    const char* filename = FUN_00109c38(L, fnameindex) + 1;
    FUN_00109fe8(L, D_004A6C10, filename, FUN_00461c10(*FUN_0045cc80()));
    FUN_001097f0(L, fnameindex);
    return LUA_ERRFILE;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ad28);
#endif
#ifdef NON_MATCHING
// luaL_loadfile (Lua 5.0 lauxlib)
s32 luaL_loadfile(void* L, const char* filename) {
    s32 fnameindex = FUN_00109770(L) + 1;
    FUN_00109fe8(L, D_004A6C28, filename);
    s32 stream = FUN_0032c890(filename, D_004A6C30, 1);
    if (stream != 0) {
        s8 c;
        FUN_0032ca98(&c, 1, 1, stream);
        FUN_0032cc08(stream, static_cast<u32>(-1), 1);
        if ((D_004CB271[c] & 8) == 0 && (D_004CB271[c] & 0x97) == 0) {
            FUN_0032ca40(stream);
            stream = FUN_0032c890(filename, D_004A6C38, 1);
            if (stream == 0) {
                return errfile(L, fnameindex);
            }
        }
        const char* chunkname = FUN_00109c38(L, -1);
        s32 status = FUN_0010a700(L, func_0019ACC8, &stream, chunkname);
        s32 readstatus = FUN_0032cd08(stream);
        FUN_0032ca40(stream);
        if (readstatus == 0) {
            FUN_001097f0(L, fnameindex);
            return status;
        }
        FUN_00109788(L, fnameindex);
    }
    return errfile(L, fnameindex);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ada8);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019AF00);
#ifdef NON_MATCHING
// luaL_loadbuffer (Lua 5.0 lauxlib)
s32 luaL_loadbuffer(void* L, const char* buff, u32 size, const char* chunkname) {
    struct {
        const char* buff;
        u32 size;
    } readerData;
    readerData.buff = buff;
    readerData.size = size;
    return FUN_0010a700(L, func_0019AF00, &readerData, chunkname);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019af28);
#endif
#ifdef NON_MATCHING
// callalert (Lua 5.0 lauxlib compatibility helper)
void callalert(void* L, s32 status) {
    if (status != 0) {
        FUN_00109f28(L, D_004A6C40);
        FUN_0010a190(L, LUA_GLOBALSINDEX);
        if (FUN_00109970(L, -1) == LUA_TFUNCTION) {
            FUN_00109860(L, -2);
            FUN_0010a620(L, 1, 0);
        } else {
            FUN_0045e398(D_0048D36C[3], D_004A6C48, FUN_00109c38(L, -2));
            FUN_00109788(L, -3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019af58);
#endif
#ifdef NON_MATCHING
s32 aux_do(void* L, s32 status) {
    if (status == 0) {
        status = FUN_0010a668(L, 0, -1, 0);
    }
    callalert(L, status);
    return status;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b018);
#endif
#ifdef NON_MATCHING
void FUN_0019b070(void* L, const char* buff, u32 size, const char* chunkname) {
    s32 status = luaL_loadbuffer(L, buff, size, chunkname);
    aux_do(L, status);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b070);
#endif
#ifdef NON_MATCHING
// luaL_dostring
void lua_dostring(void* L, const char* buff) {
    u32 size = FUN_0045d680(buff);
    FUN_0019b070(L, buff, size, buff);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b0a0);
#endif
#ifdef NON_MATCHING
void World2MatrixCleanup(void) {
    FUN_00403820(D_004E5B00, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b0f0);
#endif
#ifdef NON_MATCHING
void Init2DRenderState(void) {
    FUN_00175198(2, 0);
    FUN_00175198(3, 1);
    FUN_00175198(4, 1);
    FUN_00175198(6, 1);
    FUN_00175198(5, 2);
    FUN_00175198(7, 2);
    FUN_00175198(10, 0);
    FUN_00175198(8, 5);
    FUN_00175198(9, 6);
    FUN_00175198(0xE, 0);
    FUN_00175198(0xB, 0);
    if (gTimeCycle != NULL) {
        u32 colour = (gTimeCycle->m_nCurrentBelowHorizonGreyBlue << 16) |
                     0xFF000000U |
                     (gTimeCycle->m_nCurrentBelowHorizonGreyGreen << 8) |
                     gTimeCycle->m_nCurrentBelowHorizonGreyRed;
        FUN_00175198(0xC, colour);
    }
    FUN_00175198(0xD, 1);
    if (D_004E5B30 == 0) {
        FUN_004037e8(D_004E5B00);
        D_004E5B30 = 1;
        FUN_00460530(World2MatrixCleanup);
    }
    FUN_002f7090(D_004E5B00);
    FUN_00317ce8(D_006EDCA0);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b118);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B248);
#ifdef NON_MATCHING
u32 GetFirstAtomic(void* clump) {
    u32 result = 0;
    FUN_002c01f8(clump, (void*)func_0019B248, &result);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b258);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B288);
#ifdef NON_MATCHING
RwObject* GetFirstObject(RwFrame* frame) {
    RwObject* result = NULL;
    RwFrameForAllObjects(frame, GetFirstObjectCallback, &result);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b298);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B2C8);
#ifdef NON_MATCHING
RwTexture* GetFirstTexture(RwTexDictionary* texDict) {
    RwTexture* result = NULL;
    RwTexDictionaryForAllTextures(texDict, GetFirstTextureCallback, &result);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b2e8);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B318);
#ifdef NON_MATCHING
bool IsClumpSkinned(RpClump* clump) {
    RpAtomic* atomic = reinterpret_cast<RpAtomic*>(GetFirstAtomic(clump));
    if (atomic == NULL) {
        return false;
    }
    return RpSkinGeometryGetSkin(atomic->m_pGeometry) != NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b320);
#endif
#ifdef NON_MATCHING
RpHAnimAnimation* HAnimAnimationCreateForHierarchy(RpHAnimHierarchy* hierarchy) {
    if (hierarchy == NULL) {
        return NULL;
    }
    s32 numFrames = hierarchy->numNodes;
    RpHAnimAnimation* animation = RpHAnimAnimationCreate(1, numFrames, 0, 0.0f);
    if (animation == NULL) {
        return NULL;
    }
    CVector zero;
    FUN_0045cfb8(&zero, 0, sizeof(CVector));
    CQuaternion identity;
    identity.x = 0.0f;
    identity.y = 0.0f;
    identity.z = 0.0f;
    identity.w = 1.0f;
    RpHAnimStdKeyFrame* frame = animation->pFrames;
    for (s32 i = 0; i < numFrames; i++, frame++) {
        frame->prevFrame = NULL;
        frame->time = 0.0f;
        frame->q = identity;
        frame->t = zero;
    }
    return animation;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b358);
#endif
#ifdef NON_MATCHING
RpAtomic* GetAnimHierarchyCallback(RpAtomic* atomic, void* data) {
    *static_cast<RpHAnimHierarchy**>(data) = RpSkinAtomicGetHAnimHierarchy(atomic);
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b448);
#endif
#ifdef NON_MATCHING
RpHAnimHierarchy* GetAnimHierarchyFromSkinClump(RpClump* clump) {
    RpHAnimHierarchy* hierarchy = NULL;
    RpClumpForAllAtomics(clump, GetAnimHierarchyCallback, &hierarchy);
    return hierarchy;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b478);
#endif
#ifdef NON_MATCHING
RwFrame* GetAnimHierarchyFromClumpCB(RwFrame* frame, void* data) {
    RpHAnimHierarchy* hierarchy = RpHAnimFrameGetHierarchy(frame);
    if (hierarchy == NULL) {
        RwFrameForAllChildren(frame, GetAnimHierarchyFromClumpCB, data);
        return frame;
    }
    *static_cast<RpHAnimHierarchy**>(data) = hierarchy;
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b4a8);
#endif
#ifdef NON_MATCHING
RpHAnimHierarchy* GetAnimHierarchyFromClump(RpClump* clump) {
    RwFrame* frame = clump->m_pFrame;
    RpHAnimHierarchy* hierarchy = RpHAnimFrameGetHierarchy(frame);
    if (hierarchy == NULL) {
        RwFrameForAllChildren(frame, GetAnimHierarchyFromClumpCB, &hierarchy);
    }
    return hierarchy;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b500);
#endif
#ifdef NON_MATCHING
struct __attribute__((aligned(16))) World2PackedVec4 {
    f32 x, y, z, w;
};

void CopySkinToBoneMatrix(CMatrix* out, RpSkin* skin, s32 index) {
    World2PackedVec4* dst = reinterpret_cast<World2PackedVec4*>(out);
    World2PackedVec4* src = reinterpret_cast<World2PackedVec4*>(RpSkinGetSkinToBoneMatrices(skin)) + index * 4;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b550);
#endif
#ifdef NON_MATCHING
void GetInvertedSkinToBoneMatrix(CMatrix* out, RpSkin* skin, s32 index) {
    CMatrix matrix;
    CopySkinToBoneMatrix(&matrix, skin, index);
    RwMatrixInvert(out, &matrix);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b5b0);
#endif
#ifdef NON_MATCHING
// SkinGetBonePositionsToTable (RwHelper.cpp)
void SkinGetBonePositionsToTable(RpClump* clump, CVector* boneTable) {
    if (boneTable == NULL) {
        return;
    }
    RpAtomic* atomic = reinterpret_cast<RpAtomic*>(GetFirstAtomic(clump));
    RpSkin* skin = RpSkinGeometryGetSkin(atomic->m_pGeometry);
    RpHAnimHierarchy* hierarchy = GetAnimHierarchyFromSkinClump(clump);

    boneTable[0].x = 0.0f;
    boneTable[0].y = 0.0f;
    boneTable[0].z = 0.0f;

    s32 numBones = RpSkinGetNumBones(skin);
    s32 parent = 0;
    s32 sp = 0;
    s32 patchStack[32];
    for (s32 i = 1; i < numBones; i++) {
        CMatrix invMat;
        CMatrix parentMat;
        GetInvertedSkinToBoneMatrix(&invMat, skin, i);
        CopySkinToBoneMatrix(&parentMat, skin, parent);
        RwV3dTransformPoints(&boneTable[i], &invMat.pos, 1, &parentMat);

        u8 flags = hierarchy->pNodeInfo[i].flags;
        if ((flags & 2) != 0) {
            sp++;
            patchStack[sp] = parent;
        }
        parent = i;
        if ((flags & 1) != 0) {
            parent = patchStack[sp];
            sp--;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b5e8);
#endif
#ifdef NON_MATCHING
CVectorPad* ClipSegmentToArea(CVectorPad* out, const CVectorPad* start, const CVectorPad* end,
                              const f32* areaMin, const f32* areaMax) {
    f32 endX = end->x;
    f32 endY = end->y;
    f32 endZ = end->z;
    f32 endW = end->pad;
    f32 dx = endX - start->x;
    f32 dy = endY - start->y;
    f32 dz = endZ - start->z;
    f32 invLen = 1.0f / sqrtf_ps2(dx * dx + dy * dy + dz * dz);

    if (areaMax[1] < endY || endY < areaMin[1]) {
        f32 diff = (areaMax[1] < endY) ? (endY - areaMax[1]) : (endY - areaMin[1]);
        f32 t = 1.0f - ((diff / (dy * invLen)) * invLen);
        dx *= t;
        dy *= t;
        dz *= t;
        endX = start->x + dx;
        endY = start->y + dy;
        endZ = start->z + dz;
    }
    if (areaMax[0] < endX || endX < areaMin[0]) {
        f32 diff = (areaMax[0] < endX) ? (endX - areaMax[0]) : (endX - areaMin[0]);
        f32 t = 1.0f - ((diff / (dx * invLen)) * invLen);
        dx *= t;
        dy *= t;
        dz *= t;
        endX = start->x + dx;
        endY = start->y + dy;
        endZ = start->z + dz;
    }

    out->x = endX;
    out->y = endY;
    out->z = endZ;
    out->pad = endW;
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b718);
#endif
#ifdef NON_MATCHING
s32 TestLineIntersection(f32 radius, f32 maxT, const CVectorPad* originA, const CVectorPad* dirA,
                         const CVectorPad* originB, const CVectorPad* dirB, s32 twoD,
                         f32* outT, CVectorPad* outPos) {
    f32 dxVel = dirB->x - dirA->x;
    f32 dyVel = dirB->y - dirA->y;
    f32 dxPos = originA->x - originB->x;
    f32 dyPos = originA->y - originB->y;
    f32 radiusSq = radius * radius;

    if (dxVel != 0.0f) {
        f32 t = dxPos / dxVel;
        if (t < 0.0f) {
            return 0;
        }
        if (maxT < t) {
            return 0;
        }
        f32 ax = originA->x + t * dirA->x;
        f32 ay = originA->y + t * dirA->y;
        f32 az = originA->z + t * dirA->z;
        f32 bx = originB->x + t * dirB->x;
        f32 by = originB->y + t * dirB->y;
        f32 bz = originB->z + t * dirB->z;
        f32 diffX = ax - bx;
        f32 diffY = ay - by;
        f32 diffZ = az - bz;
        if (twoD == 0) {
            outPos->x = bx;
            outPos->y = by;
            outPos->z = bz;
            outPos->pad = 0.0f;
            if (diffX * diffX + diffY * diffY + diffZ * diffZ < radiusSq) {
                *outT = t;
                return 1;
            }
        } else {
            if (diffX * diffX + diffY * diffY < radiusSq) {
                outPos->z = 0.0f;
                outPos->x = bx;
                outPos->y = by;
                *outT = t;
                return 1;
            }
        }
    }

    if (dyVel == 0.0f) {
        return 0;
    }
    f32 t = dyPos / dyVel;
    if (t < 0.0f) {
        return 0;
    }
    if (maxT < t) {
        return 0;
    }
    f32 ax = originA->x + t * dirA->x;
    f32 ay = originA->y + t * dirA->y;
    f32 az = originA->z + t * dirA->z;
    f32 bx = originB->x + t * dirB->x;
    f32 by = originB->y + t * dirB->y;
    f32 bz = originB->z + t * dirB->z;
    f32 diffX = ax - bx;
    f32 diffY = ay - by;
    f32 diffZ = az - bz;
    if (twoD == 0) {
        outPos->x = bx;
        outPos->y = by;
        outPos->z = bz;
        outPos->pad = 0.0f;
        if (diffX * diffX + diffY * diffY + diffZ * diffZ < radiusSq) {
            *outT = t;
            return 1;
        }
    } else {
        if (diffX * diffX + diffY * diffY < radiusSq) {
            outPos->z = 0.0f;
            outPos->x = bx;
            outPos->y = by;
            *outT = t;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b920);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 BuildMeshDrawPackets(CWorld2MeshDrawDesc* desc, u32 count, u32 mask, CWorld2SlotLayout* layout) {
    s32 packetCount = 0;
    if (count != 0) {
        u32 start = 0;
        do {
            u32 next = start + layout->m_nStride;
            u32 newStart = count;
            if (next < count) {
                newStart = next - 2;
            }
            start = newStart;
            packetCount++;
        } while (start != count);
    }

    u32 hasColor = mask & 1;
    u32 hasTexCoord = mask & 4;
    s32 chunksPerPacket = 3;
    for (u32 bits = mask; bits != 0; bits >>= 1) {
        chunksPerPacket += static_cast<s32>(bits & 1);
    }
    if (hasColor != 0) {
        chunksPerPacket += 3;
    }
    if (hasTexCoord != 0) {
        chunksPerPacket += 3;
    }

    void* packetBuffer = FUN_002bd178(chunksPerPacket * packetCount * 0x10);
    void* arrayMemory = FUN_002bd148(0x0C);
    CGenericArray* array = FUN_0019c180(reinterpret_cast<CGenericArray*>(arrayMemory),
                                       packetCount, packetBuffer);

    if (count != 0) {
        CWorld2DrawChunk* packetCursor = reinterpret_cast<CWorld2DrawChunk*>(packetBuffer);
        u32 start = 0;
        s32 packetIndex = 0;
        do {
            u32 stride = layout->m_nStride;
            u32 len;
            u32 next;
            if (start + stride < count) {
                len = stride;
                next = start + stride - 2;
            } else {
                len = count - start;
                next = count;
            }

            CWorld2DrawChunk* packet = packetCursor;
            array->items[packetIndex++] = packet;

            // Header: vertex stream setup.
            packet->m_nWord0 = 0x10000001;
            packet->m_nWord1 = 0;
            packet->m_nWord2 = 0x10000000;
            packet->m_nWord3 = (layout->m_nFormat10 - 1) | 0x6C010000;
            packet++;

            packet->m_nWord0 = 0;
            packet->m_nWord1 = 0;
            packet->m_nWord2 = len;
            packet->m_nWord3 = len | 0x8000;
            packet++;

            if (hasColor != 0) {
                packet->m_nWord0 = 0x30000000;
                packet->m_nWord1 = 0;
                packet->m_nWord2 = 0x20000000;
                packet->m_nWord3 = 0x40404040;
                packet++;

                packet->m_nWord0 = 0x10000001;
                packet->m_nWord1 = 0;
                packet->m_nWord2 = 0;
                packet->m_nWord3 = 0x30000000;
                packet++;

                union {
                    f32 f[4];
                    u32 u[4];
                } transform;
                FUN_0039cd88(0.0f, 0.0f, 0.0f, 0.0f, transform.f);
                packet->m_nWord0 = transform.u[0];
                packet->m_nWord1 = transform.u[1];
                packet->m_nWord2 = transform.u[2];
                packet->m_nWord3 = transform.u[3];
                packet++;

                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pPosition + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat10 | 0x7C000000;
                packet++;
            }

            if ((mask & 2) != 0) {
                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pAltCoord + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat14 | 0x6C000000;
                packet++;
            }

            if (hasTexCoord != 0) {
                packet->m_nWord0 = 0x30000000;
                packet->m_nWord1 = 0;
                packet->m_nWord2 = 0x20000000;
                packet->m_nWord3 = 0x50505050;
                packet++;

                packet->m_nWord0 = 0x10000001;
                packet->m_nWord1 = 0;
                packet->m_nWord2 = 0;
                packet->m_nWord3 = 0x30000000;
                packet++;

                union {
                    f32 f[4];
                    u32 u[4];
                } transform;
                FUN_0039cd88(0.0f, 0.0f, 1.0f, 0.0f, transform.f);
                packet->m_nWord0 = transform.u[0];
                packet->m_nWord1 = transform.u[1];
                packet->m_nWord2 = transform.u[2];
                packet->m_nWord3 = transform.u[3];
                packet++;

                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pTexCoord + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat18 | 0x7C000000;
                packet++;
            }

            if ((mask & 8) != 0) {
                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pUnk08 + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat1C | 0x6C000000;
                packet++;
            }

            if ((mask & 0x10) != 0) {
                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pUnk10 + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat20 | 0x6C000000;
                packet++;
            }

            if ((mask & 0x20) != 0) {
                packet->m_nWord0 = len | 0x30000000;
                packet->m_nWord1 = reinterpret_cast<u32>(desc->m_pUnk14 + start * sizeof(CVectorPad));
                packet->m_nWord2 = 0;
                packet->m_nWord3 = (len << 16) | layout->m_nFormat24 | 0x6C000000;
                packet++;
            }

            packet->m_nWord0 = 0x60000000;
            packet->m_nWord1 = 0;
            packet->m_nWord2 = 0;
            packet->m_nWord3 = 0;
            packet++;

            packetCursor = packet;
            start = next;
        } while (start != count);
    }

    return reinterpret_cast<s32>(array);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019bd10);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019C178);
#ifdef NON_MATCHING
// CGenericArray constructor helper
CGenericArray* FUN_0019c180(CGenericArray* array, s32 count, void* extra) {
    array->count = count;
    array->items = (void**)FUN_002bd178(count * 4);
    array->extra = extra;
    return array;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c180);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c1c8);
#ifdef NON_MATCHING
void* FUN_0019c1d0(void* array, s32 index) {
    return ((CGenericArray*)array)->items[index];
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c1d0);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019C1E8);
#ifdef NON_MATCHING
CBoat* CBoat::Construct(s32 modelIndex, u8 createdBy) {
    FUN_003e5ff8(this, createdBy);
    m_vtable = &D_0048FCD8;
    FUN_0045cfb8(&m_boom, 0, sizeof(m_boom));
    FUN_003e5fa8(&m_nUnk460);

    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(modelIndex));
    m_vehType = (modelIndex == 0xE9) ? 2 : 1;
    m_nUnk444 = 0;
    m_nUnk358 = 1;
    m_bUnk448 = 0;
    m_nUnk47C = 0;
    m_nUnk480 = 0;
    m_nUnk484 = 0;
    m_fMovingRotation = 0.0f;
    m_fMovingSpeed = 0.0f;
    m_fSkimmerThingTimer = 0.0f;
    m_nPoliceShoutTimer = D_004CD104;
    m_vecUnk450.x = 0.0f;
    m_vecUnk450.y = 0.0f;
    m_vecUnk450.z = 0.0f;
    m_vecUnk450.pad = 0.0f;
    m_nUnk460 = 3;

    SetModelIndex(static_cast<u32>(modelIndex));

    m_pHandlingData = mi->m_pHandlingData;
    m_pFlyingHandlingData = mi->m_pFlyingHandlingData;
    m_pHandling168 = mi->m_pHandling168;
    pBoatHandling = reinterpret_cast<tBoatHandlingData*>(mi->m_pBoatHandlingData);
    FUN_003f3398(this);
    FUN_003f3790(this);

    tHandlingData* handling = reinterpret_cast<tHandlingData*>(m_pHandlingData);
    m_fMass = handling->m_fMass;
    m_fTurnMass = handling->m_fTurnMass * 0.5f;
    m_vecTurnSpeedAvg = handling->m_vecCentreOfMass;
    f32 drag = handling->m_fDragMult;
    if (0.01f < drag) {
        m_fAirResistance = drag * 0.0005f;
    } else {
        m_fAirResistance = drag;
    }
    m_fElasticity = 0.1f;

    m_nBoatFlags = 0x07;
    m_bUnk425 = 0;
    m_fSteerAngle = 0.0f;
    m_fGasPedal = 0.0f;
    m_fBrakePedal = 0.0f;
    m_nUnk428 = 0;
    m_nUnk434 = 0;
    m_fDamage = 0.0f;
    m_pSetOnFireEntity = NULL;
    m_nPhysicalFlags |= 0x0400010000000000ULL;
    m_fPercentSubmerged = handling->m_fBuoyancy;
    m_fPrevVolumeUnderWater = 7.0f;
    m_fOrientation = -9999.99f;
    m_fVolumeUnderWater = 7.0f;

    u16* wakeData = reinterpret_cast<u16*>(FUN_002bd148(0x184));
    wakeData[0] = 0;
    m_pUnk2CC = wakeData;
    m_nAmmoInClip = 0x14;

    if (m_nModelIndex == 0xF8) {
        m_boom.Init(-0.31415927f, 0.31415927f, 0, 2);
    } else {
        m_boom.Init(-0.62831855f, 0.62831855f, 0, 2);
    }

    m_pUnk170 = FUN_001778a8(FUN_002bd148(0x760));
    m_pUnk174 = FUN_001778a8(FUN_002bd148(0x760));
    m_nUnk44C = 0;
    if (m_nModelIndex == 0xDB) {
        m_nFlags268 |= 0x1000000ULL;
    }
    return this;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c200);
#endif
#ifdef NON_MATCHING
void CBoat_Destruct(CBoat* self, s32 flags) {
    self->m_vtable = &D_0048FCD8;
    FUN_003e5fd0(&self->m_nUnk460, 2);
    FUN_003e66f8(self, 0);
    if (flags & 1) {
        FUN_003e6910(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c548);
#endif
#ifdef NON_MATCHING
void CBoat::SetModelIndex(u32 modelIndex) {
    FUN_003e6998(this, modelIndex);
    SetupModelNodes();
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c5b0);
#endif
#ifdef NON_MATCHING
void CBoat::SetupModelNodes() {
    for (s32 i = 10; i >= 0; i--) {
        m_aBoatNodes[i] = NULL;
    }
    FUN_001072b8(m_pRwObject, m_aBoatNodes);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c5e0);
#endif
#ifdef NON_MATCHING
void CBoat::GetComponentWorldPosition(s32 component, CVector4* pos) {
    CMatrix* nodeMatrix = static_cast<CMatrix*>(FUN_001b50b0(m_aBoatNodes[component]));
    CVectorPad* nodePos = &nodeMatrix->pos;
    CVector4 position;
    position.x = nodePos->x;
    position.y = nodePos->y;
    position.z = nodePos->z;
    *pos = position;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c628);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_0019C688);

/* CBoat & Lights & Unicode */
#ifdef NON_MATCHING
struct CBoatMatrixAttached : public CMatrix {
    CMatrix* m_pMatrix;         // 0x40
    void* m_pEntry;             // 0x44
    u64 m_bOwnsMatrix : 1;      // 0x48 bit 0
    u64 m_nFlagsRest : 63;

    inline CBoatMatrixAttached() {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
    }

    inline ~CBoatMatrixAttached() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            FUN_002c04c8(m_pMatrix);
        }
    }

    inline void CopyFromMatrix(const CMatrix& rhs) {
        right.x = rhs.right.x; right.y = rhs.right.y; right.z = rhs.right.z;
        up.x = rhs.up.x;       up.y = rhs.up.y;       up.z = rhs.up.z;
        at.x = rhs.at.x;       at.y = rhs.at.y;       at.z = rhs.at.z;
        pos.x = rhs.pos.x;     pos.y = rhs.pos.y;     pos.z = rhs.pos.z;
    }

    inline void Attach(CMatrix* mat, bool owner = false) {
        if (m_pMatrix != NULL && m_bOwnsMatrix) {
            FUN_002c04c8(m_pMatrix);
        }
        m_pMatrix = mat;
        m_bOwnsMatrix = owner;
        CopyFromMatrix(*m_pMatrix);
    }

    inline void UpdateRW() {
        if (m_pMatrix != NULL) {
            m_pMatrix->right.x = right.x; m_pMatrix->right.y = right.y; m_pMatrix->right.z = right.z;
            m_pMatrix->up.x = up.x;       m_pMatrix->up.y = up.y;       m_pMatrix->up.z = up.z;
            m_pMatrix->at.x = at.x;       m_pMatrix->at.y = at.y;       m_pMatrix->at.z = at.z;
            m_pMatrix->pos.x = pos.x;     m_pMatrix->pos.y = pos.y;     m_pMatrix->pos.z = pos.z;
        }
    }

    inline const CVectorPad& GetForward() const { return up; }
};

// Logic-verified against SLUS_215.90 (CBoat::PreRender)
void CBoat::PreRender() {
    FUN_003ef900(this);
    CBoatMatrixAttached matrix;
    const s16 modelIndex = m_nModelIndex;

    if (modelIndex == 0x116) { // MI_SKIMMER
        m_fMovingRotation += m_fMovingSpeed * D_004CD110;
        m_fMovingRotation = FUN_0044a8e8(m_fMovingRotation, 6.2831855f);

        f32 alphaScale = (m_fMovingSpeed + m_fMovingSpeed) * 2.546479f;
        if (alphaScale > 1.0f) {
            alphaScale = 1.0f;
        }
        s32 alpha = static_cast<s32>((1.0f - alphaScale) * 255.0f);

        if (m_nEntityStatus == STATUS_PLAYER || m_nEntityStatus == STATUS_PLAYER_REMOTE) {
            if (m_aBoatNodes[BOAT_RUDDER] != NULL) {
                f32 rudderSine = FUN_0044a2d0(m_fSteerAngle) * 0.38397247f;
                matrix.Attach(&m_aBoatNodes[BOAT_RUDDER]->modelling);
                CVectorPad pos = matrix.GetPosition();
                matrix.SetRotate(0.0f, 0.0f, -m_fSteerAngle);
                matrix.Rotate(0.0f, rudderSine, 0.0f);
                matrix.Translate(pos);
                matrix.UpdateRW();
            }
            if (m_aBoatNodes[BOAT_FLAP_LEFT] != NULL) {
                matrix.Attach(&m_aBoatNodes[BOAT_FLAP_LEFT]->modelling);
                CVectorPad pos = matrix.GetPosition();
                matrix.SetRotateX(-m_fSteerAngle);
                matrix.Translate(pos);
                matrix.UpdateRW();
            }
            if (m_aBoatNodes[BOAT_FLAP_RIGHT] != NULL) {
                matrix.Attach(&m_aBoatNodes[BOAT_FLAP_RIGHT]->modelling);
                CVectorPad pos = matrix.GetPosition();
                matrix.SetRotateX(m_fSteerAngle);
                matrix.Translate(pos);
                matrix.UpdateRW();
            }
            if (m_aBoatNodes[BOAT_REARFLAP_LEFT] != NULL) {
                matrix.Attach(&m_aBoatNodes[BOAT_REARFLAP_LEFT]->modelling);
                CVectorPad pos = matrix.GetPosition();
                s32 steeringUpDown = CPad::GetPad(0)->GetSteeringUpDown();
                matrix.SetRotateX(static_cast<f32>(-steeringUpDown) * 0.0078125f);
                matrix.Translate(pos);
                matrix.UpdateRW();
            }
            if (m_aBoatNodes[BOAT_REARFLAP_RIGHT] != NULL) {
                matrix.Attach(&m_aBoatNodes[BOAT_REARFLAP_RIGHT]->modelling);
                CVectorPad pos = matrix.GetPosition();
                s32 steeringUpDown = CPad::GetPad(0)->GetSteeringUpDown();
                matrix.SetRotateX(static_cast<f32>(-steeringUpDown) * 0.0078125f);
                matrix.Translate(pos);
                matrix.UpdateRW();
            }
        }

        f32 dir = 1.0f;
        s32 solidIdx = 9;
        s32 blurIdx = 10;
        do {
            if (m_aBoatNodes[solidIdx] != NULL) {
                FUN_003f2380((dir + dir) * m_fMovingRotation, m_aBoatNodes[solidIdx], 1, 1);
                RwObject* atomic = NULL;
                RwFrameForAllObjects(m_aBoatNodes[solidIdx], GetBoatAtomicObjectCB, &atomic);
                if (atomic != NULL) {
                    FUN_003eee30(this, atomic, alpha);
                }
            }
            if (m_aBoatNodes[blurIdx] != NULL) {
                FUN_003f2380(-dir * m_fMovingRotation, m_aBoatNodes[blurIdx], 1, 1);
                RwObject* atomic = NULL;
                RwFrameForAllObjects(m_aBoatNodes[blurIdx], GetBoatAtomicObjectCB, &atomic);
                if (atomic != NULL) {
                    s32 blurAlpha = 0x96 - alpha;
                    if (blurAlpha < 0) {
                        blurAlpha = 0;
                    }
                    FUN_003eee30(this, atomic, blurAlpha);
                }
            }
            if (solidIdx == 12) {
                solidIdx = 14;
                dir = -1.0f;
                blurIdx = 15;
            } else {
                solidIdx = 0;
            }
        } while (solidIdx != 0);

        if (m_aBoatNodes[BOAT_MOVING] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_MOVING]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateY(m_fMovingRotation);
            matrix.Translate(pos);
            matrix.UpdateRW();

            RwObject* atomic = NULL;
            RwFrameForAllObjects(m_aBoatNodes[BOAT_MOVING], BoatWingObjectCB, &atomic);
            if (atomic != NULL) {
                FUN_003eee30(this, atomic, alpha);
            }
        }
        if (m_aBoatNodes[BOAT_WINDSCREEN] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_WINDSCREEN]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateY(-m_fMovingRotation);
            matrix.Translate(pos);
            matrix.UpdateRW();

            RwObject* atomic = NULL;
            RwFrameForAllObjects(m_aBoatNodes[BOAT_WINDSCREEN], BoatWingObjectCB, &atomic);
            if (atomic != NULL) {
                s32 blurAlpha = 0x96 - alpha;
                if (blurAlpha < 0) {
                    blurAlpha = 0;
                }
                FUN_003eee30(this, atomic, blurAlpha);
            }
        }
        FUN_0038a118(this, 3);
    } else if (modelIndex == static_cast<s16>(-0x3E5) || modelIndex == 0x115 || modelIndex == 0xF9 ||
               modelIndex == 0x101 || modelIndex == 0xE1 || modelIndex == 0xF8) {
        if (m_aBoatNodes[BOAT_RUDDER] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_RUDDER]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateZ(-m_fSteerAngle);
            matrix.Translate(pos);
            matrix.UpdateRW();
        }
        if (m_aBoatNodes[BOAT_REARFLAP_LEFT] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_REARFLAP_LEFT]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateZ(-m_fSteerAngle);
            matrix.Translate(pos);
            matrix.UpdateRW();
        }
        if (m_aBoatNodes[BOAT_REARFLAP_RIGHT] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_REARFLAP_RIGHT]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateZ(-m_fSteerAngle);
            matrix.Translate(pos);
            matrix.UpdateRW();
        }
    }

    if (modelIndex == 0xF9 || modelIndex == 0xF8) { // MI_RIO / MI_MARQUIS
        if (m_aBoatNodes[BOAT_FLAP_LEFT] != NULL) {
            f32 axes[3];
            FUN_0045cfb8(axes, 0, 0xC);
            FUN_002f40b0(&m_boom, this);
            axes[m_boom.m_nAxis] = m_boom.m_fAngle;

            matrix.Attach(&m_aBoatNodes[BOAT_FLAP_LEFT]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotate(axes[0], axes[1], axes[2]);
            matrix.Translate(pos);
            matrix.UpdateRW();
        }
    }

    if (modelIndex == 0xF9) { // MI_RIO
        if (m_aBoatNodes[BOAT_FLAP_RIGHT] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_FLAP_RIGHT]->modelling);
            CVectorPad pos = matrix.GetPosition();
            f32 flapHeading = matrix.GetForward().Heading();
            f32 boatHeading = GetForward().Heading();
            f32 rot = -0.7853982f - (flapHeading + boatHeading);
            FUN_00369178(rot);
            if (rot > 1.5707964f) {
                rot = 3.1415927f - rot;
            } else if (rot < -1.5707964f) {
                rot = -3.1415927f - rot;
            }
            if (rot > 1.0995574f) {
                rot = 1.0995574f;
            } else if (rot < -1.0995574f) {
                rot = -1.0995574f;
            }

            m_fMovingSpeed += (D_004CD2A4 * 0.008f + 0.002f) * rot;
            f32 speed = m_fMovingSpeed;
            f32 speedDecay = FUN_0044aa28(0.9985f, D_004CD110);
            f32 speedDenom = speed * 500.0f;
            speedDenom = speed * speedDenom + 1.0f;
            m_fMovingSpeed = speed * (speedDecay * (1.0f / speedDenom));

            f32 angle = flapHeading + m_fMovingSpeed * D_004CD110;
            matrix.SetRotateZ(angle);
            matrix.Translate(pos);
            matrix.UpdateRW();
        }
        if (m_aBoatNodes[BOAT_MOVING] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_MOVING]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateY(m_fMovingRotation);
            matrix.Translate(pos);
            matrix.UpdateRW();

            CVectorPad wind(0.707f, 0.707f, 0.0f);
            wind *= (D_004CD2A4 + 0.15f) * 0.4f;
            CVectorPad move = m_vecFrictionMoveSpeed + wind;
            m_fMovingRotation += move.Magnitude() * D_004CD110;
        }
    } else if (modelIndex == 0xDB || modelIndex == 0xD6) {
        if (m_aBoatNodes[BOAT_MOVING] != NULL) {
            matrix.Attach(&m_aBoatNodes[BOAT_MOVING]->modelling);
            CVectorPad pos = matrix.GetPosition();
            matrix.SetRotateZ(m_fMovingRotation);
            matrix.Translate(pos);
            matrix.UpdateRW();

            if (D_0048A154 != 0) {
                RpAtomic* atomic = reinterpret_cast<RpAtomic*>(GetFirstObject(m_aBoatNodes[BOAT_MOVING]));
                void (*renderFn)(RpAtomic*) = atomic->m_pRenderCallback;
                if (renderFn == NULL || renderFn == (void (*)(RpAtomic*))0xAAAAAAAA) {
                    FUN_0039ec18(atomic);
                } else {
                    renderFn(atomic);
                }
            }
        }
        m_fMovingRotation += D_004CD110 * 0.02f;
    }

    if (m_vehType == 2 && m_aBoatNodes[BOAT_MOVING] != NULL) {
        matrix.Attach(&m_aBoatNodes[BOAT_MOVING]->modelling);
        CVectorPad pos = matrix.GetPosition();
        f32 angle = m_vecMoveSpeed.z * D_00486498;
        if (angle < -D_0048649C) {
            angle = -D_0048649C;
        } else if (angle > D_0048649C) {
            angle = D_0048649C;
        }
        matrix.SetRotateY(angle);
        matrix.Translate(pos);
        matrix.UpdateRW();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c690);
#endif

void FUN_0019ecc8(void* boat) {
    u8* p = (u8*)boat;
    s16 modelIdx = *(s16*)(p + 0x56);
    u32 mi = (modelIdx < D_004CD10C) ? D_00486518[modelIdx] : 0;
    FUN_00395190(mi, p + 0x224, p + 0x228);
    *(s32*)(p + 0x288) = (s32)D_004CD104 + 3000;
    if (D_0048A154 == 0) {
        FUN_003c3e58(boat);
    }
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::RenderWaterOutPolys)
void CBoat::RenderWaterOutPolys() {
    extern s32 bWheelsOnlyCheat __asm__("D_0048A154");

    if (m_nEntityStatus == STATUS_WRECKED) {
        return;
    }

    const s16 modelIndex = m_nModelIndex;
    if (modelIndex == 0x116 || modelIndex == 0xE9) {
        return;
    }

    KeepWaterOutIndices[0] = 0;
    KeepWaterOutIndices[1] = 2;
    KeepWaterOutIndices[2] = 1;
    KeepWaterOutIndices[3] = 1;
    KeepWaterOutIndices[4] = 2;
    KeepWaterOutIndices[5] = 3;

    for (s32 i = 0; i < 4; i++) {
        KeepWaterOutVertices[i].color = 0x00FFFFFF;
    }

    switch (modelIndex) {
    case 0xF7:
        KeepWaterOutVertices[0].x = -0.8f;
        KeepWaterOutVertices[0].y = 1.5f;
        KeepWaterOutVertices[0].z = 0.8f;
        KeepWaterOutVertices[1].x = 0.8f;
        KeepWaterOutVertices[1].y = 1.5f;
        KeepWaterOutVertices[1].z = 0.8f;
        KeepWaterOutVertices[2].x = -1.0f;
        KeepWaterOutVertices[2].y = -1.367f;
        KeepWaterOutVertices[2].z = 0.65f;
        KeepWaterOutVertices[3].x = 1.0f;
        KeepWaterOutVertices[3].y = -1.367f;
        KeepWaterOutVertices[3].z = 0.65f;
        break;

    case 0xD6:
        KeepWaterOutVertices[0].x = -1.66f;
        KeepWaterOutVertices[0].y = -4.48f;
        KeepWaterOutVertices[0].z = 0.83f;
        KeepWaterOutVertices[1].x = 1.66f;
        KeepWaterOutVertices[1].y = -4.48f;
        KeepWaterOutVertices[1].z = 0.83f;
        KeepWaterOutVertices[2].x = -1.9f;
        KeepWaterOutVertices[2].y = 2.83f;
        KeepWaterOutVertices[2].z = 1.0f;
        KeepWaterOutVertices[3].x = 1.9f;
        KeepWaterOutVertices[3].y = 2.83f;
        KeepWaterOutVertices[3].z = 1.0f;
        break;

    case -997:
        KeepWaterOutVertices[0].x = -0.797f;
        KeepWaterOutVertices[0].y = 1.641f;
        KeepWaterOutVertices[0].z = 0.573f;
        KeepWaterOutVertices[1].x = 0.797f;
        KeepWaterOutVertices[1].y = 1.641f;
        KeepWaterOutVertices[1].z = 0.573f;
        KeepWaterOutVertices[2].x = -0.865f;
        KeepWaterOutVertices[2].y = -1.444f;
        KeepWaterOutVertices[2].z = 0.509f;
        KeepWaterOutVertices[3].x = 0.865f;
        KeepWaterOutVertices[3].y = -1.444f;
        KeepWaterOutVertices[3].z = 0.509f;
        break;

    case 0xB9:
        KeepWaterOutVertices[0].x = -1.222f;
        KeepWaterOutVertices[0].y = 3.7f;
        KeepWaterOutVertices[0].z = 1.0f;
        KeepWaterOutVertices[1].x = 1.222f;
        KeepWaterOutVertices[1].y = 3.7f;
        KeepWaterOutVertices[1].z = 1.0f;
        KeepWaterOutVertices[2].x = -1.2f;
        KeepWaterOutVertices[2].y = -1.3f;
        KeepWaterOutVertices[2].z = 1.0f;
        KeepWaterOutVertices[3].x = 1.2f;
        KeepWaterOutVertices[3].y = -1.3f;
        KeepWaterOutVertices[3].z = 1.0f;
        break;

    case 0xDB:
        KeepWaterOutVertices[0].x = -1.45f;
        KeepWaterOutVertices[0].y = 1.9f;
        KeepWaterOutVertices[0].z = 0.96f;
        KeepWaterOutVertices[1].x = 1.45f;
        KeepWaterOutVertices[1].y = 1.9f;
        KeepWaterOutVertices[1].z = 0.96f;
        KeepWaterOutVertices[2].x = -1.45f;
        KeepWaterOutVertices[2].y = -3.75f;
        KeepWaterOutVertices[2].z = 0.96f;
        KeepWaterOutVertices[3].x = 1.45f;
        KeepWaterOutVertices[3].y = -3.75f;
        KeepWaterOutVertices[3].z = 0.96f;
        break;

    case 0xD7:
        KeepWaterOutVertices[0].x = -1.0f;
        KeepWaterOutVertices[0].y = 3.5f;
        KeepWaterOutVertices[0].z = 1.0f;
        KeepWaterOutVertices[1].x = 1.0f;
        KeepWaterOutVertices[1].y = 3.5f;
        KeepWaterOutVertices[1].z = 1.0f;
        KeepWaterOutVertices[2].x = -1.24f;
        KeepWaterOutVertices[2].y = -1.367f;
        KeepWaterOutVertices[2].z = 1.0f;
        KeepWaterOutVertices[3].x = 1.24f;
        KeepWaterOutVertices[3].y = -1.367f;
        KeepWaterOutVertices[3].z = 1.0f;
        break;

    case 0xE1:
        KeepWaterOutVertices[0].x = -1.4f;
        KeepWaterOutVertices[0].y = -5.7f;
        KeepWaterOutVertices[0].z = 0.6f;
        KeepWaterOutVertices[1].x = 1.4f;
        KeepWaterOutVertices[1].y = -5.7f;
        KeepWaterOutVertices[1].z = 0.6f;
        KeepWaterOutVertices[2].x = -1.7f;
        KeepWaterOutVertices[2].y = 1.0f;
        KeepWaterOutVertices[2].z = 0.6f;
        KeepWaterOutVertices[3].x = 1.7f;
        KeepWaterOutVertices[3].y = 1.0f;
        KeepWaterOutVertices[3].z = 0.6f;
        break;

    case 0x101:
        KeepWaterOutVertices[0].x = -1.2f;
        KeepWaterOutVertices[0].y = 1.0f;
        KeepWaterOutVertices[0].z = 1.6f;
        KeepWaterOutVertices[1].x = 1.2f;
        KeepWaterOutVertices[1].y = 1.0f;
        KeepWaterOutVertices[1].z = 1.6f;
        KeepWaterOutVertices[2].x = -1.24f;
        KeepWaterOutVertices[2].y = -2.5f;
        KeepWaterOutVertices[2].z = 1.2f;
        KeepWaterOutVertices[3].x = 1.24f;
        KeepWaterOutVertices[3].y = -2.5f;
        KeepWaterOutVertices[3].z = 1.2f;
        break;

    case 0xF8:
        KeepWaterOutVertices[0].x = -1.246f;
        KeepWaterOutVertices[0].y = -1.373f;
        KeepWaterOutVertices[0].z = 0.787f;
        KeepWaterOutVertices[1].x = 1.246f;
        KeepWaterOutVertices[1].y = -1.373f;
        KeepWaterOutVertices[1].z = 0.787f;
        KeepWaterOutVertices[2].x = -1.023f;
        KeepWaterOutVertices[2].y = -5.322f;
        KeepWaterOutVertices[2].z = 0.787f;
        KeepWaterOutVertices[3].x = 1.023f;
        KeepWaterOutVertices[3].y = -5.322f;
        KeepWaterOutVertices[3].z = 0.787f;
        break;

    case 0xF9:
        KeepWaterOutVertices[0].x = -1.3f;
        KeepWaterOutVertices[0].y = -1.016f;
        KeepWaterOutVertices[0].z = 0.51f;
        KeepWaterOutVertices[1].x = 1.3f;
        KeepWaterOutVertices[1].y = -1.016f;
        KeepWaterOutVertices[1].z = 0.51f;
        KeepWaterOutVertices[2].x = -1.3f;
        KeepWaterOutVertices[2].y = -2.832f;
        KeepWaterOutVertices[2].z = 0.51f;
        KeepWaterOutVertices[3].x = 1.3f;
        KeepWaterOutVertices[3].y = -2.832f;
        KeepWaterOutVertices[3].z = 0.51f;
        break;

    case 0xFA:
        KeepWaterOutVertices[0].x = -1.886f;
        KeepWaterOutVertices[0].y = -2.347f;
        KeepWaterOutVertices[0].z = -0.3f;
        KeepWaterOutVertices[1].x = 1.886f;
        KeepWaterOutVertices[1].y = -2.347f;
        KeepWaterOutVertices[1].z = -0.3f;
        KeepWaterOutVertices[2].x = -1.886f;
        KeepWaterOutVertices[2].y = -4.67f;
        KeepWaterOutVertices[2].z = -0.2f;
        KeepWaterOutVertices[3].x = 1.886f;
        KeepWaterOutVertices[3].y = -4.67f;
        KeepWaterOutVertices[3].z = -0.2f;
        break;

    case 0x102:
        KeepWaterOutVertices[0].x = -1.8f;
        KeepWaterOutVertices[0].y = 2.5f;
        KeepWaterOutVertices[0].z = 0.9f;
        KeepWaterOutVertices[1].x = 1.8f;
        KeepWaterOutVertices[1].y = 2.5f;
        KeepWaterOutVertices[1].z = 0.9f;
        KeepWaterOutVertices[2].x = -1.8f;
        KeepWaterOutVertices[2].y = -2.0f;
        KeepWaterOutVertices[2].z = 0.9f;
        KeepWaterOutVertices[3].x = 1.8f;
        KeepWaterOutVertices[3].y = -2.0f;
        KeepWaterOutVertices[3].z = 0.9f;
        break;

    case 0x108:
        KeepWaterOutVertices[0].x = -1.4f;
        KeepWaterOutVertices[0].y = 0.0f;
        KeepWaterOutVertices[0].z = 0.7f;
        KeepWaterOutVertices[1].x = 1.4f;
        KeepWaterOutVertices[1].y = 0.0f;
        KeepWaterOutVertices[1].z = 0.7f;
        KeepWaterOutVertices[2].x = -1.5f;
        KeepWaterOutVertices[2].y = -3.8f;
        KeepWaterOutVertices[2].z = 0.4f;
        KeepWaterOutVertices[3].x = 1.5f;
        KeepWaterOutVertices[3].y = -3.8f;
        KeepWaterOutVertices[3].z = 0.4f;
        break;

    case 0x115:
        KeepWaterOutVertices[0].x = -1.22f;
        KeepWaterOutVertices[0].y = -3.0f;
        KeepWaterOutVertices[0].z = 1.0f;
        KeepWaterOutVertices[1].x = 1.22f;
        KeepWaterOutVertices[1].y = -3.0f;
        KeepWaterOutVertices[1].z = 1.0f;
        KeepWaterOutVertices[2].x = -1.24f;
        KeepWaterOutVertices[2].y = 2.0f;
        KeepWaterOutVertices[2].z = 0.846f;
        KeepWaterOutVertices[3].x = 1.24f;
        KeepWaterOutVertices[3].y = 2.0f;
        KeepWaterOutVertices[3].z = 0.846f;
        break;

    default:
        return;
    }

    KeepWaterOutVertices[0].u = 0.0f;
    KeepWaterOutVertices[0].v = 0.0f;
    KeepWaterOutVertices[1].u = 1.0f;
    KeepWaterOutVertices[1].v = 0.0f;
    KeepWaterOutVertices[2].u = 0.0f;
    KeepWaterOutVertices[2].v = 1.0f;
    KeepWaterOutVertices[3].u = 1.0f;
    KeepWaterOutVertices[3].v = 1.0f;

    FUN_00175198(1, gpWaterRaster);
    FUN_00175198(0xB, 0);
    if (bWheelsOnlyCheat == 0 &&
        FUN_002fbfa8(KeepWaterOutVertices, 4, (u32)m_pMatrix, 1) != 0) {
        FUN_002fc2e8(3, KeepWaterOutIndices, 6);
        FUN_002fc1f0();
    }

    if (modelIndex == 0x115) {
        KeepWaterOutVertices[0].x = -1.087f;
        KeepWaterOutVertices[0].y = 0.831f;
        KeepWaterOutVertices[0].z = 0.381f;
        KeepWaterOutVertices[1].x = 1.087f;
        KeepWaterOutVertices[1].y = 0.831f;
        KeepWaterOutVertices[1].z = 0.381f;
        KeepWaterOutVertices[2].x = -1.097f;
        KeepWaterOutVertices[2].y = -2.977f;
        KeepWaterOutVertices[2].z = 0.381f;
        KeepWaterOutVertices[3].x = 1.097f;
        KeepWaterOutVertices[3].y = -2.977f;
        KeepWaterOutVertices[3].z = 0.381f;

        KeepWaterOutVertices[0].u = 0.0f;
        KeepWaterOutVertices[0].v = 0.0f;
        KeepWaterOutVertices[1].u = 1.0f;
        KeepWaterOutVertices[1].v = 0.0f;
        KeepWaterOutVertices[2].u = 0.0f;
        KeepWaterOutVertices[2].v = 1.0f;
        KeepWaterOutVertices[3].u = 1.0f;
        KeepWaterOutVertices[3].v = 1.0f;

        if (bWheelsOnlyCheat == 0 &&
            FUN_002fbfa8(KeepWaterOutVertices, 4, (u32)m_pMatrix, 1) != 0) {
            FUN_002fc2e8(3, KeepWaterOutIndices, 6);
            FUN_002fc1f0();
        }
    }

    FUN_00175198(0xB, 1);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ed50);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::ProcessControlInputs)
void FUN_0019f728(CBoat* boat, u8 padNum) {
    CPad* pad = CPad::GetPad((s32)padNum);
    bool pedalsReset = false;

    if (pad->GetBrake() != 0) {
        pad = CPad::GetPad((s32)padNum);
        if (pad->GetAccelerate() != 0) {
            pad = CPad::GetPad((s32)padNum);
            if (pad->GetHandBrake() == 0) {
                boat->m_fAccelerate = 0.0f;
                boat->m_fBrake = 0.0f;
                pedalsReset = true;
            }
        }
    }

    if (!pedalsReset) {
        pad = CPad::GetPad((s32)padNum);
        if (pad->GetHandBrake() == 0) {
            f32 brake = (f32)CPad::GetPad((s32)padNum)->GetBrake() * 0.003921569f;
            f32 value = boat->m_fBrake + (brake - boat->m_fBrake) * 0.1f;
            if (value < 0.0f) {
                value = 0.0f;
            }
            if (value > 1.0f) {
                value = 1.0f;
            }
            boat->m_fBrake = value;
        } else {
            boat->m_fBrake = 0.0f;
        }

        if (boat->m_fBrake < 0.05f) {
            boat->m_fBrake = 0.0f;
            f32 accelerate = (f32)CPad::GetPad((s32)padNum)->GetAccelerate() * 0.003921569f;
            boat->m_fAccelerate = accelerate;
        } else {
            boat->m_fAccelerate = -boat->m_fBrake * 0.3f;
        }
    }

    f32 steering = (f32)CPad::GetPad((s32)padNum)->GetSteeringLeftRight();
    f32 newSteering = boat->m_fSteeringLeftRight +
                      (-steering * 0.0078125f - boat->m_fSteeringLeftRight) * 0.2f;
    if (newSteering < -1.0f) {
        newSteering = -1.0f;
    }
    if (newSteering > 1.0f) {
        newSteering = 1.0f;
    }
    boat->m_fSteeringLeftRight = newSteering;

    if (boat->m_vehType == 2) {
        f32 upDown = (f32)CPad::GetPad((s32)padNum)->GetSteeringUpDown();
        f32 value = boat->m_vecUnk450.x +
                    (-upDown * 0.0078125f - boat->m_vecUnk450.x) * D_004CD110 * 0.2f;
        if (value < -1.0f) {
            value = -1.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        boat->m_vecUnk450.x = value;

        f32 leftRight = (f32)CPad::GetPad((s32)padNum)->GetSteeringLeftRight();
        value = boat->m_vecUnk450.y +
                (-leftRight * 0.0078125f - boat->m_vecUnk450.y) * D_004CD110 * 0.2f;
        if (value < -1.0f) {
            value = -1.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        boat->m_vecUnk450.y = value;
    }

    f32 steer = boat->m_fSteeringLeftRight;
    f32 steeringSq = (steer < 0.0f) ? -(steer * steer) : (steer * steer);
    tHandlingData* handling = (tHandlingData*)boat->m_pHandlingData;
    boat->m_fGasPedal = boat->m_fAccelerate;
    boat->m_fSteerAngle = steeringSq * 0.017453294f * handling->m_fSteeringLock;

    pad = CPad::GetPad(0);
    if (pad->DisablePlayerControls != 0 ||
        CPad::GetPad(0)->bApplyBrakes != 0 ||
        boat->m_bSuperBrake != 0) {
        boat->m_fBrakePedal = 1.0f;
        FUN_003f3718(boat, 1);
        boat->m_fGasPedal = 0.0f;
        FUN_00237c30(FUN_0024a430());

        CVectorPad speed = boat->m_vecFrictionMoveSpeed;
        f32 magnitude = CVectorSqrt(speed.x * speed.x + speed.y * speed.y + speed.z * speed.z);
        if (magnitude > 0.1f) {
            f32 scale = 0.1f / magnitude;
            CVectorPad clampedSpeed(speed.x * scale, speed.y * scale, speed.z * scale);
            FUN_003562c0(boat, &clampedSpeed);
        }
    }

    if (boat->m_nModelIndex == 0xDB && boat->m_nEntityStatus == STATUS_PLAYER) {
        CVectorPad gunSources[2];
        gunSources[0].x = -1.0f;
        gunSources[0].y = 4.98f;
        gunSources[0].z = 1.46f;
        gunSources[1].x = 1.0f;
        gunSources[1].y = 4.98f;
        gunSources[1].z = 1.46f;

        pad = CPad::GetPad(0);
        if (pad->GetCarGunFired() != 0 &&
            (u32)(boat->m_nGunFiringTime + 0x5A) < D_004CD104) {
            CWeapon weapon;
            FUN_002c0ce8(&weapon, 0x1C, 5000);

            for (s32 i = 0; i < 2; i++) {
                CVectorPad pos = boat->m_matrix * gunSources[i] +
                                 boat->m_vecFrictionMoveSpeed * D_004CD110;
                CVectorPad dir = pos;
                FUN_002c3e48(&weapon, boat, &pos, 0, 0, 0);
                dir.x = 0.0f;
                dir.y = 0.1f;
                FUN_002c5ab0(0.025f, boat, &pos, &dir);
                FUN_002fa458(0.0f, 1.0f, D_00520D60, boat->m_audioEntityId, 0x37);
                boat->m_nGunFiringTime = D_004CD104;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019f728);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::ProcessControl)
void FUN_0019fda0(void* param_1) {
    CBoat* boat = (CBoat*)param_1;
    tHandlingData* handling = (tHandlingData*)boat->m_pHandlingData;
    tBoatHandlingData* boatHandling = (tBoatHandlingData*)boat->m_pHandling168;

    if (boat->m_pDriver != NULL) {
        FUN_001f3060(boat->m_pDriver);
    }
    FUN_00177c98(boat->m_pUnk170);
    FUN_00177c98(boat->m_pUnk174);

    bool onLand = boat->m_fDamageImpulse > 0.0f && boat->DamageNormal().z > 0.1f;

    CPed* playerPed = (CPed*)FUN_0024a430();
    if (playerPed->m_nWantedLevel > 0 && boat->m_nModelIndex == 0xDB) {
        CVehicle* playerVehicle = (CVehicle*)FUN_0024a2d0();
        if (playerVehicle != NULL &&
            playerVehicle->GetVehicleAppearance() == VEHICLE_APPEARANCE_BOAT &&
            boat->AutoPilot.m_nCarMission > 1 &&
            (boat->AutoPilot.m_nCarMission < 6 || boat->AutoPilot.m_nCarMission == 0x15) &&
            boat->m_nPoliceShoutTimer < D_004CD104) {
            FUN_002fa458(0.0f, 1.0f, D_00520D60, boat->m_audioEntityId, 0x72);
            u32 random = FUN_00408058();
            boat->m_nPoliceShoutTimer = D_004CD104 + (random & 0xFFF) + 4500;
        }
    }

    u32 splashColor = FUN_001ce738(0.5f, 0.5f, gTimeCycle, 0xA0, 0xC4);
    u32 jetColor = FUN_001ce738(0.9f, 0.85f, gTimeCycle, 0xC4, 0xE4);
    FUN_001ce738(0.6f, 0.5f, gTimeCycle, 0xC4, 0xE4);

    FUN_003eee68(boat);
    FUN_003e9e38(boat);

    switch (boat->m_nEntityStatus) {
    case STATUS_PLAYER:
        boat->m_bIsAnchored = false;
        boat->m_fOrientation = -9999.99f;
        if (boat->m_matrix.at.z < -0.6f) {
            break;
        }
        boat->ProcessControlInputs(0);
        if ((boat->m_nFlags268 & 0x1000000ULL) != 0) {
            FUN_002cf868(boat);
        }
        if ((boat->m_nFlags268 & 0x800000ULL) != 0) {
            if (FUN_00285f40(FUN_002852a8(0)) != 0) {
                FUN_002cfdf8(boat);
            }
        }
        if (D_004CD138 != 1) {
            FUN_002cf4a8(boat);
        }
        break;

    case STATUS_SIMPLE:
        boat->m_bIsAnchored = false;
        boat->m_fOrientation = -9999.99f;
        FUN_00428c48(boat);
        FUN_00348988(boat);
        boat->bBoatInWater = true;
        boat->m_nOutOfWaterCounter = 0;
        boat->m_bIsInWater = true;
        boat->bPropellerInWater = true;
        return;

    case STATUS_PHYSICS:
        boat->m_bIsAnchored = false;
        boat->m_fOrientation = -9999.99f;
        FUN_00428c48(boat);
        FUN_004380e0(boat);
        break;

    case STATUS_ABANDONED:
    case STATUS_WRECKED: {
        boat->bBoatInWater = true;
        boat->m_nOutOfWaterCounter = 0;
        boat->m_bIsInWater = true;
        boat->bPropellerInWater = true;
        if (boat->m_vehType == 2) {
            boat->m_fSteerAngle = handling->m_fSteeringLock * 0.017453294f;
            FUN_003f3718(boat, 0);
            boat->m_fGasPedal = 0.0f;
            boat->m_fBrakePedal = 1.0f;
            boat->m_vecUnk450.x = 0.0f;
            boat->m_vecUnk450.y = 0.0f;
        } else {
            boat->m_fSteerAngle = 0.0f;
            FUN_003f3718(boat, 0);
            boat->m_fGasPedal = 0.0f;
            boat->m_fBrakePedal = 0.9f;
        }
        boat->m_vecUnk450.z = 0.0f;
        boat->m_vecUnk450.pad = 0.0f;

        CVectorPad* playerCentre = (CVectorPad*)FUN_0024a4d0();
        CVectorPad diff(boat->m_matrix.pos.x - playerCentre->x,
                        boat->m_matrix.pos.y - playerCentre->y,
                        boat->m_matrix.pos.z - playerCentre->z);
        if (boat->m_nEntityStatus == STATUS_ABANDONED &&
            sqrtf_ps2(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) > 150.0f) {
            FUN_00356288(0.0f, 0.0f, 0.0f, boat);
            boat->m_vecMoveSpeed.x = 0.0f;
            boat->m_vecMoveSpeed.y = 0.0f;
            boat->m_vecMoveSpeed.z = 0.0f;
            return;
        }
        break;
    }

    default:
        break;
    }

    typedef void (*VehicleDamageFn)(CBoat*, f32, u16, void*, void*, void*, s32);
    ((VehicleDamageFn)((void**)boat->m_vtable)[0xD4 / 4])(boat, 0.0f, 0, NULL, NULL, NULL, 0x2A);
    bool separateTurnForce = boat->m_bHasHitWall;
    FUN_00348988(boat);

    if (boat->m_nModelIndex == 0x116) {
        CVectorPad speed = boat->m_vecFrictionMoveSpeed;
        if (boat->m_matrix.pos.x > 1550.0f) {
            if (speed.x > 0.0f) {
                speed.x = -speed.x;
            }
            f32 heading = (-boat->m_matrix.up.x == 0.0f && boat->m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : FUN_0044a648(-boat->m_matrix.up.x, boat->m_matrix.up.y);
            if (heading < 0.0f) {
                FUN_003a60c8(-heading, boat);
            }
        } else if (boat->m_matrix.pos.x < -2100.0f) {
            if (speed.x < 0.0f) {
                speed.x = -speed.x;
            }
            f32 heading = (-boat->m_matrix.up.x == 0.0f && boat->m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : FUN_0044a648(-boat->m_matrix.up.x, boat->m_matrix.up.y);
            if (heading > 0.0f) {
                FUN_003a60c8(-heading, boat);
            }
        }
        if (boat->m_matrix.pos.y > 1900.0f) {
            if (speed.y > 0.0f) {
                speed.y = -speed.y;
            }
            f32 heading = (-boat->m_matrix.up.x == 0.0f && boat->m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : FUN_0044a648(-boat->m_matrix.up.x, boat->m_matrix.up.y);
            if (heading < 1.5707964f && heading > 0.0f) {
                volatile f32 newHeading = 3.1415927f - heading;
                FUN_003a60c8(newHeading, boat);
            } else if (heading < -1.5707964f && heading < 0.0f) {
                FUN_003a60c8(-3.1415927f - heading, boat);
            }
        } else if (boat->m_matrix.pos.y < -1900.0f) {
            if (speed.y < 0.0f) {
                speed.y = -speed.y;
            }
            f32 heading = (-boat->m_matrix.up.x == 0.0f && boat->m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : FUN_0044a648(-boat->m_matrix.up.x, boat->m_matrix.up.y);
            if (heading > 1.5707964f) {
                FUN_003a60c8(3.1415927f - heading, boat);
            } else if (heading < -1.5707964f) {
                FUN_003a60c8(-3.1415927f - heading, boat);
            }
        }
        FUN_003562c0(boat, &speed);
    }

    CVectorPad buoyancyPoint;
    buoyancyPoint.x = 0.0f;
    buoyancyPoint.y = 0.0f;
    buoyancyPoint.z = 0.0f;
    buoyancyPoint.pad = 0.0f;
    CVectorPad buoyancyImpulse;
    buoyancyImpulse.x = 0.0f;
    buoyancyImpulse.y = 0.0f;
    buoyancyImpulse.z = 0.0f;
    buoyancyImpulse.pad = 0.0f;

    s32 hasWater = FUN_0036a090(boat->m_fPercentSubmerged, &D_006F3F20, boat,
                                &buoyancyPoint, &buoyancyImpulse, separateTurnForce);
    if (hasWater == 0) {
        if (boat->m_nOutOfWaterCounter < 5) {
            boat->m_vecMoveSpeed.x = 0.0f;
            boat->m_vecMoveSpeed.y = 0.0f;
            boat->m_vecMoveSpeed.z = 0.0f;
            boat->m_nOutOfWaterCounter++;
        } else if (boat->m_vehType == 2) {
            boat->m_fSkimmerWakeLevel = -1.0f;
        }
        boat->bBoatInWater = false;
        boat->m_bIsInWater = false;
        if (boat->m_vehType == 2 && !onLand) {
            FUN_001a3150(boat, 1);
        }
    } else {
        boat->m_nOutOfWaterCounter = 0;
        f32 buoyancyThreshold = boat->m_fMass * D_004CD110 * 0.00080000004f;
        if (buoyancyThreshold * buoyancyThreshold <
            buoyancyImpulse.x * buoyancyImpulse.x +
            buoyancyImpulse.y * buoyancyImpulse.y +
            buoyancyImpulse.z * buoyancyImpulse.z) {
            if (boat->m_bFlag21 && boat->m_matrix.pos.z > -15.0f) {
                buoyancyImpulse.x *= 0.5f;
                buoyancyImpulse.y *= 0.5f;
                buoyancyImpulse.z *= 0.5f;
            }
            boat->bBoatInWater = true;
            boat->m_bIsInWater = true;
            if (boat->m_matrix.at.z < -0.6f) {
                if (boat->m_vehType == 2) {
                    boat->m_nFlags268 &= ~0x400ULL;
                    FUN_001a4b20(boat);
                    f32 impulse = D_004CD110 * 10.0f;
                    FUN_00347e78(impulse * boat->m_matrix.right.x,
                                 impulse * boat->m_matrix.right.y,
                                 impulse * boat->m_matrix.right.z,
                                 boat->m_vecTurnSpeedAvg.x + boat->m_matrix.at.x,
                                 boat->m_vecTurnSpeedAvg.y + boat->m_matrix.at.y,
                                 boat->m_vecTurnSpeedAvg.z + boat->m_matrix.at.z, boat);
                } else {
                    boat->m_nFlags268 |= 0x400ULL;
                    if (boat->m_pDriver != NULL) {
                        ((CPed*)boat->m_pDriver)->m_nPhysicalFlags |= 0x0400000000000000ULL;
                        FUN_001d7940(D_004CD110, boat->m_pDriver, 0, 0x2E, 0, 0, 0);
                    }
                }
            } else {
                boat->m_nFlags268 &= ~0x400ULL;
            }
        } else {
            boat->bBoatInWater = false;
            boat->m_bIsInWater = false;
            boat->m_nFlags268 &= ~0x400ULL;
        }

        if (boat->m_vehType == 2) {
            if (separateTurnForce) {
                boat->m_fSkimmerWakeLevel = 0.0f;
            }
            if (boat->m_fSkimmerWakeLevel < 0.0f) {
                CVectorPad forward = boat->m_matrix.up;
                CVectorPad speed = boat->m_vecFrictionMoveSpeed;
                f32 lengthSq = forward.x * forward.x + forward.y * forward.y + forward.z * forward.z;
                if (lengthSq <= 0.0f) {
                    forward.x = 1.0f;
                } else {
                    f32 inv = 1.0f / sqrtf_ps2(lengthSq);
                    forward.x *= inv;
                    forward.y *= inv;
                    forward.z *= inv;
                }
                lengthSq = speed.x * speed.x + speed.y * speed.y + speed.z * speed.z;
                if (lengthSq <= 0.0f) {
                    speed.x = 1.0f;
                } else {
                    f32 inv = 1.0f / sqrtf_ps2(lengthSq);
                    speed.x *= inv;
                    speed.y *= inv;
                    speed.z *= inv;
                }
                f32 t = fabsf_ps2(boat->m_matrix.up.z + D_0048648C);
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                f32 wake = D_0048647C * (1.0f - fabsf_ps2(boat->m_matrix.right.z)) *
                           (1.0f - t) * DotProduct(forward, speed) *
                           fabsf_ps2(boat->m_matrix.up.z);
                if (wake < 0.0f) {
                    wake = 0.0f;
                } else if (wake > D_0048647C) {
                    wake = D_0048647C;
                }
                boat->m_fSkimmerWakeLevel = wake;
                if (boat->m_nEntityStatus == STATUS_PLAYER) {
                    FUN_002839d0(boat->m_matrix.pos.x, boat->m_matrix.pos.y,
                                 boat->m_matrix.pos.z, FUN_002852a8(0), 0xF0, 0x80);
                }
            }
            if (boat->m_fSkimmerWakeLevel > 0.0f) {
                f32 steerX = boat->m_vecUnk450.x;
                f32 next = boat->m_fSkimmerWakeLevel - D_004CD110;
                boat->m_fSkimmerWakeLevel = next;
                if (steerX < 0.0f) {
                    boat->m_fSkimmerWakeLevel = next + steerX * D_004CD110 * D_00486484;
                    f32 impulse = -steerX * D_00486490;
                    FUN_00347e78(impulse * boat->m_matrix.at.x,
                                 impulse * boat->m_matrix.at.y,
                                 impulse * boat->m_matrix.at.z,
                                 boat->m_matrix.up.x, boat->m_matrix.up.y,
                                 boat->m_matrix.up.z, boat);
                } else {
                    boat->m_fSkimmerWakeLevel = next + steerX * D_004CD110 * D_00486480;
                }
                f32 steerY = boat->m_vecUnk450.y;
                if (fabsf_ps2(steerY) > 0.1f) {
                    boat->m_fSkimmerWakeLevel -= fabsf_ps2(steerY) * D_004CD110 * D_00486488;
                }
                if (boat->m_fSkimmerWakeLevel < 0.0f) {
                    boat->m_fSkimmerWakeLevel = 0.0f;
                } else {
                    buoyancyImpulse.x *= D_00486478;
                    buoyancyImpulse.y *= D_00486478;
                    buoyancyImpulse.z *= D_00486478;
                }
            }
        }

        boat->m_fVolumeUnderWater = D_006F3F20;
        if (boat->m_nModelIndex == 0x116 && boat->m_matrix.at.z < -0.5f &&
            fabsf_ps2(boat->m_vecFrictionMoveSpeed.x) < 0.2f &&
            fabsf_ps2(boat->m_vecFrictionMoveSpeed.y) < 0.2f) {
            FUN_00347d20(buoyancyImpulse.x * 0.03f,
                         buoyancyImpulse.y * 0.03f,
                         buoyancyImpulse.z * 0.03f, boat);
        } else {
            FUN_00347d20(buoyancyImpulse.x, buoyancyImpulse.y,
                         buoyancyImpulse.z, boat);
        }
        if (separateTurnForce) {
            FUN_00347e78(buoyancyImpulse.x * 0.4f,
                         buoyancyImpulse.y * 0.4f,
                         buoyancyImpulse.z * 0.4f,
                         buoyancyPoint.x, buoyancyPoint.y,
                         buoyancyPoint.z, boat);
        }

        if (boat->m_nModelIndex == 0x116) {
            bool applySkimmerSpecial = false;
            if (boat->m_fSkimmerThingTimer == 0.0f) {
                if (boat->m_matrix.up.z < -0.5f &&
                    boat->m_matrix.at.z > -0.5f &&
                    boat->m_vecFrictionMoveSpeed.z < -0.15f &&
                    boat->m_fMass * D_004CD110 * 8.0000005e-05f < buoyancyImpulse.z &&
                    buoyancyImpulse.z < boat->m_fMass * D_004CD110 * 0.0032000002f) {
                    applySkimmerSpecial = true;
                }
            } else {
                applySkimmerSpecial = true;
            }
            if (applySkimmerSpecial) {
                f32 turnImpulse = boat->m_matrix.up.z * buoyancyImpulse.z *
                                  -0.00017f * boat->m_fTurnMass * D_004CD110;
                FUN_00347e78(turnImpulse * boat->m_matrix.up.x,
                             turnImpulse * boat->m_matrix.up.y,
                             turnImpulse * boat->m_matrix.up.z,
                             boat->m_matrix.at.x, boat->m_matrix.at.y,
                             boat->m_matrix.at.z, boat);
                boat->bBoatInWater = false;
                f32 moveImpulse = (boat->m_vecFrictionMoveSpeed.x * boat->m_matrix.up.x +
                                   boat->m_vecFrictionMoveSpeed.y * boat->m_matrix.up.y +
                                   boat->m_vecFrictionMoveSpeed.z * boat->m_matrix.up.z) *
                                  boat->m_fTurnMass * -0.5f;
                FUN_00347d20(moveImpulse * boat->m_matrix.up.x,
                             moveImpulse * boat->m_matrix.up.y,
                             moveImpulse * boat->m_matrix.up.z, boat);
                if (boat->m_fSkimmerThingTimer == 0.0f) {
                    boat->m_fSkimmerThingTimer = (f32)D_004CD104 + 300.0f;
                } else if (boat->m_fSkimmerThingTimer < (f32)D_004CD104) {
                    boat->m_fSkimmerThingTimer = 0.0f;
                }
            }
        }

        if (boat->m_vehType == 2) {
            FUN_001a3150(boat, 0);
        }

        if (!onLand && boat->bBoatInWater && boat->m_matrix.at.z > 0.0f) {
            f32 impulse = boatHandling->m_fAqPlaneForce * buoyancyImpulse.z *
                          (boat->m_vecFrictionMoveSpeed.x * boat->m_vecFrictionMoveSpeed.x +
                           boat->m_vecFrictionMoveSpeed.y * boat->m_vecFrictionMoveSpeed.y +
                           boat->m_vecFrictionMoveSpeed.z * boat->m_vecFrictionMoveSpeed.z) *
                          D_004CD110 * 0.5f;
            if (boat->m_nModelIndex == 0x116) {
                impulse = boat->m_fGasPedal * impulse + impulse;
            } else if (boat->m_fGasPedal > 0.05f) {
                impulse = impulse * boat->m_fGasPedal;
            } else {
                impulse = 0.0f;
            }
            f32 limit = boatHandling->m_fAqPlaneLimit * boat->m_fMass * 0.008f * D_004CD110;
            if (limit < impulse) {
                impulse = limit;
            }
            FUN_00347d20(impulse * boat->m_matrix.at.x,
                         impulse * boat->m_matrix.at.y,
                         impulse * boat->m_matrix.at.z, boat);
            f32 offset = boatHandling->m_fAqPlaneOffset;
            FUN_00347e78(impulse * boat->m_matrix.at.x,
                         impulse * boat->m_matrix.at.y,
                         impulse * boat->m_matrix.at.z,
                         buoyancyPoint.x - offset * boat->m_matrix.up.x,
                         buoyancyPoint.y - offset * boat->m_matrix.up.y,
                         buoyancyPoint.z - offset * boat->m_matrix.up.z, boat);
        }

        if ((boat->m_nFlags268 & 0x400ULL) == 0) {
            f32 fwdSpeed = 1.0f;
            bool moving = false;
            if (fabsf_ps2(boat->m_fGasPedal) > 0.05f) {
                moving = true;
            } else {
                fwdSpeed = sqrtf_ps2(boat->m_vecFrictionMoveSpeed.x * boat->m_vecFrictionMoveSpeed.x +
                                     boat->m_vecFrictionMoveSpeed.y * boat->m_vecFrictionMoveSpeed.y);
                moving = fwdSpeed > 0.01f;
            }

            if (moving) {
                if (boat->bBoatInWater && fwdSpeed > 0.05f && boat->m_pUnk2CC != NULL) {
                    FUN_0035aeb8(boat->m_pUnk2CC, boat);
                }

                f32 steerFactor = 1.0f;
                if (boat->m_nEntityStatus == STATUS_PLAYER) {
                    f32 steerLoss = handling->m_fTractionBias *
                                    (boat->m_vecFrictionMoveSpeed.x * boat->m_matrix.up.x +
                                     boat->m_vecFrictionMoveSpeed.y * boat->m_matrix.up.y +
                                     boat->m_vecFrictionMoveSpeed.z * boat->m_matrix.up.z);
                    if (boat->m_vehType != 2) {
                        if (FUN_00285fa0(FUN_002852a8(0)) != 0) {
                            steerLoss *= 0.5f;
                        }
                    }
                    steerFactor = 1.0f - steerLoss;
                    if (steerFactor < 0.0f) {
                        steerFactor = 0.0f;
                    } else if (steerFactor > 1.0f) {
                        steerFactor = 1.0f;
                    }
                }

                CColModel* colModel = ((CBaseModelInfo*)D_00486518[boat->m_nModelIndex])->GetColModel();
                f32 boundMinY = colModel->m_boundBox.m_vecMin.y * boatHandling->m_fThrustY;
                f32 boundMinZ = colModel->m_boundBox.m_vecMin.z * boatHandling->m_fThrustZ;
                CVectorPad propeller;
                propeller.x = boat->m_matrix.up.x * boundMinY + boat->m_matrix.at.x * boundMinZ;
                propeller.y = boat->m_matrix.up.y * boundMinY + boat->m_matrix.at.y * boundMinZ;
                propeller.z = boat->m_matrix.up.z * boundMinY + boat->m_matrix.at.z * boundMinZ;
                propeller.pad = 0.0f;

                CVectorPad propellerWorld;
                propellerWorld.x = boat->m_matrix.pos.x + propeller.x;
                propellerWorld.y = boat->m_matrix.pos.y + propeller.y;
                propellerWorld.z = boat->m_matrix.pos.z + propeller.z;
                propellerWorld.pad = 0.0f;

                f32 steerSin = FUN_0044a2d0(-boat->m_fSteerAngle * steerFactor);
                f32 steerCos = FUN_0044a0e0(-boat->m_fSteerAngle * steerFactor);
                f32 waterLevel = 0.0f;
                FUN_0026ee50(propellerWorld.x, propellerWorld.y, propellerWorld.z, &waterLevel, 1);

                if (waterLevel <= propellerWorld.z - 0.5f) {
                    boat->bPropellerInWater = false;
                } else {
                    f32 propellerDepth = (waterLevel - propellerWorld.z) + 0.5f;
                    if (propellerDepth > 1.0f) {
                        propellerDepth = 1.0f;
                    } else {
                        propellerDepth = propellerDepth * propellerDepth;
                    }
                    bool bSlowAhead = false;
                    boat->bPropellerInWater = true;

                    if (boat->m_nModelIndex == 0x116) {
                        bSlowAhead = true;
                    } else {
                        if (fabsf_ps2(boat->m_fGasPedal) < 0.5f) {
                            bSlowAhead = boat->m_nEntityStatus != STATUS_PLAYER;
                        }

                        f32 speedX = boat->m_vecFrictionMoveSpeed.x;
                        f32 speedY = boat->m_vecFrictionMoveSpeed.y;
                        f32 speedZ = boat->m_vecFrictionMoveSpeed.z;
                        f32 forceFactor = 1.0f;
                        f32 dotForward = speedX * boat->m_matrix.up.x +
                                         speedY * boat->m_matrix.up.y +
                                         speedZ * boat->m_matrix.up.z;

                        if (boat->m_fGasPedal < 0.0f) {
                            if (speedX * speedX + speedY * speedY + speedZ * speedZ > 0.001f &&
                                dotForward > 0.0f) {
                                forceFactor = handling->m_fBrakeDeceleration * 2500.0f;
                            }
                        }

                        f32 dirX = -steerSin;
                        f32 dirY = steerCos;
                        f32 dirZ = -fabsf_ps2(boat->m_fSteerAngle);
                        f32 forceDirX = boat->m_matrix.right.x * dirX +
                                        boat->m_matrix.up.x * dirY +
                                        boat->m_matrix.at.x * dirZ;
                        f32 forceDirY = boat->m_matrix.right.y * dirX +
                                        boat->m_matrix.up.y * dirY +
                                        boat->m_matrix.at.y * dirZ;
                        f32 forceDirZ = boat->m_matrix.right.z * dirX +
                                        boat->m_matrix.up.z * dirY +
                                        boat->m_matrix.at.z * dirZ;

                        forceFactor *= propellerDepth;
                        f32 gasAbs = fabsf_ps2(boat->m_fGasPedal);
                        f32 forceX = forceDirX * forceFactor * gasAbs * 40.0f *
                                     handling->m_fEngineAcceleration * boat->m_fMass;
                        f32 forceY = forceDirY * forceFactor * gasAbs * 40.0f *
                                     handling->m_fEngineAcceleration * boat->m_fMass;
                        f32 forceZ = forceDirZ * forceFactor * gasAbs * 40.0f *
                                     handling->m_fEngineAcceleration * boat->m_fMass;

                        f32 turnForceX = forceX;
                        f32 turnForceY = forceY;
                        f32 turnForceZ = forceZ;
                        if (gasAbs < 0.1f) {
                            f32 speed2D = sqrtf_ps2(speedX * speedX + speedY * speedY);
                            f32 altFactor = 1.0f;
                            if (speed2D < 0.15f) {
                                altFactor = speed2D * 6.6666665f;
                            }
                            if (boat->m_fGasPedal < 0.0f) {
                                altFactor = -altFactor;
                            }
                            altFactor = fabsf_ps2(altFactor);
                            f32 ax = propellerDepth * forceDirX;
                            f32 ay = propellerDepth * forceDirY;
                            f32 az = propellerDepth * forceDirZ;
                            ax = ax * altFactor * 40.0f * handling->m_fEngineAcceleration * boat->m_fMass;
                            ay = ay * altFactor * 40.0f * handling->m_fEngineAcceleration * boat->m_fMass;
                            az = az * altFactor * 40.0f * handling->m_fEngineAcceleration * boat->m_fMass;
                            if (az > 0.2f) {
                                az = (1.2f - az) * (1.2f - az) + 0.2f;
                            }
                            turnForceX = ax;
                            turnForceY = ay;
                            turnForceZ = az;
                        }

                        if (forceZ > 0.8f) {
                            f32 groundZ = 0.0f;
                            s32 hit = FUN_0026ee50(boat->m_matrix.pos.x, boat->m_matrix.pos.y,
                                                   boat->m_matrix.pos.z, &groundZ, 0);
                            if (hit == 0 || groundZ <= boat->m_matrix.pos.z) {
                                forceX *= D_00486494;
                                forceY *= D_00486494;
                                forceZ = 0.0f;
                            }
                        } else if (forceZ > 0.2f) {
                            forceZ = (1.2f - forceZ) * (1.2f - forceZ) + 0.2f;
                        }

                        if (!onLand) {
                            if (boat->m_fGasPedal < 0.0f) {
                                FUN_00347d20(D_004CD110 * -forceX,
                                             D_004CD110 * -forceY,
                                             D_004CD110 * -forceZ, boat);
                            } else {
                                FUN_00347d20(D_004CD110 * forceX,
                                             D_004CD110 * forceY,
                                             D_004CD110 * forceZ, boat);
                            }

                            f32 thrustAppZ = boatHandling->m_fThrustAppZ;
                            if (dotForward > 0.0f) {
                                FUN_00347e78(D_004CD110 * turnForceX,
                                             D_004CD110 * turnForceY,
                                             D_004CD110 * turnForceZ,
                                             propeller.x - thrustAppZ * boat->m_matrix.at.x,
                                             propeller.y - thrustAppZ * boat->m_matrix.at.y,
                                             propeller.z - thrustAppZ * boat->m_matrix.at.z, boat);
                            } else {
                                FUN_00347e78(D_004CD110 * -turnForceX,
                                             D_004CD110 * -turnForceY,
                                             D_004CD110 * -turnForceZ,
                                             propeller.x - thrustAppZ * boat->m_matrix.at.x,
                                             propeller.y - thrustAppZ * boat->m_matrix.at.y,
                                             propeller.z - thrustAppZ * boat->m_matrix.at.z, boat);
                            }

                            f32 rightForce = -(boat->m_matrix.right.x * turnForceX +
                                               boat->m_matrix.right.y * turnForceY +
                                               boat->m_matrix.right.z * turnForceZ) *
                                             handling->m_fTractionMultiplier;
                            FUN_00347e78(D_004CD110 * rightForce * boat->m_matrix.right.x,
                                         D_004CD110 * rightForce * boat->m_matrix.right.y,
                                         D_004CD110 * rightForce * boat->m_matrix.right.z,
                                         boat->m_matrix.at.x, boat->m_matrix.at.y,
                                         boat->m_matrix.at.z, boat);
                        } else {
                            if (boat->m_fGasPedal < 0.0f) {
                                forceX *= 5.0f;
                                forceY *= 5.0f;
                            }
                            if (forceZ < 0.0f) {
                                forceZ = 0.0f;
                            }
                            FUN_00347d20(D_004CD110 * forceX,
                                         D_004CD110 * forceY,
                                         D_004CD110 * forceZ, boat);
                        }

                        f32 jetX = forceX * -0.04f;
                        f32 jetY = forceY * -0.04f;
                        f32 jetZ = forceZ * -0.04f;
                        if (boat->m_fGasPedal > 0.0f) {
                            if (boat->m_nEntityStatus == STATUS_PLAYER) {
                                volatile bool cameraSpecial =
                                    TheCamera.Cams[TheCamera.ActiveCam].Mode == 1 ||
                                    TheCamera.WhoIsInControlOfTheCamera == 3;
                                CColModel* playerModel =
                                    ((CBaseModelInfo*)D_00486518[boat->m_nModelIndex])->GetColModel();
                                volatile f32 sternY = playerModel->m_boundBox.m_vecMin.y;
                                (void)cameraSpecial;
                                (void)sternY;
                            } else if (FUN_003c42c0(boat) != 0 &&
                                       ((((u32)boat->m_nRandomSeed + D_004CD124) & 1) != 0) &&
                                       FUN_0036f130(&propellerWorld) <
                                           D_006F4CA0 * D_006F4CA0 * 4900.0f) {
                                jetX *= 3.5f;
                                jetY *= 3.5f;
                                jetZ = 0.015f;
                                propellerWorld.z += 0.5f;
                                CVectorPad jetDir(jetX, jetY, jetZ);
                                f32 r1 = FUN_004080b8();
                                f32 r2 = FUN_004080b8();
                                FUN_001e9078(1.25f, 0x2D, &propellerWorld, &jetDir, 0,
                                             &jetColor, (s32)(r1 * 5.0f),
                                             (s32)(r2 * 90.0f), 1);
                                CVectorPad scaledJet(jetX * 0.75f, jetY * 0.75f,
                                                     jetZ * 0.75f);
                                f32 r3 = FUN_004080b8();
                                f32 r4 = FUN_004080b8();
                                FUN_001e9078(0.5f, 0x2C, &propellerWorld, &scaledJet, 0,
                                             &splashColor, (s32)(r3 * 30.0f),
                                             (s32)(r4 * 45.0f), 3);
                            }
                        }
                    }

                    if (!onLand && bSlowAhead) {
                        f32 slowForwardSpeed = boat->m_vecFrictionMoveSpeed.x * boat->m_matrix.up.x +
                                               boat->m_vecFrictionMoveSpeed.y * boat->m_matrix.up.y +
                                               boat->m_vecFrictionMoveSpeed.z * boat->m_matrix.up.z;
                        f32 force = handling->m_fTractionLoss * slowForwardSpeed;
                        if (boat->m_fTurnMass * 0.01f < force) {
                            force = boat->m_fTurnMass * 0.01f;
                        }
                        f32 gas = boat->m_fGasPedal;
                        f32 gasAbs2 = fabsf_ps2(gas);
                        if (gasAbs2 > 0.01f) {
                            f32 mult = boat->m_nEntityStatus == STATUS_PLAYER ? 1.3f : 1.5f;
                            force = force * mult * (0.55f - gasAbs2);
                        }
                        if ((gas < 0.0f && force > 0.0f) ||
                            (gas > 0.0f && force < 0.0f)) {
                            force = -force;
                        }
                        f32 rightForce = force * -steerSin;
                        f32 slowX = boat->m_matrix.right.x * rightForce * propellerDepth;
                        f32 slowY = boat->m_matrix.right.y * rightForce * propellerDepth;
                        f32 slowZ = boat->m_matrix.right.z * rightForce * propellerDepth;
                        FUN_00347d20(D_004CD110 * slowX,
                                     D_004CD110 * slowY,
                                     D_004CD110 * slowZ, boat);
                        FUN_00347e78(D_004CD110 * slowX,
                                     D_004CD110 * slowY,
                                     D_004CD110 * slowZ,
                                     propeller.x, propeller.y, propeller.z, boat);
                        f32 steerForce = ((rightForce * 0.75f) / steerFactor) *
                                         maxf_ps2(D_004CD110, 0.5f);
                        FUN_00347e78(steerForce * boat->m_matrix.right.x,
                                     steerForce * boat->m_matrix.right.y,
                                     steerForce * boat->m_matrix.right.z,
                                     boat->m_matrix.at.x, boat->m_matrix.at.y,
                                     boat->m_matrix.at.z, boat);
                    }
                }
            }
        }

        if (handling->m_fSuspensionBias != 0.0f) {
            f32 rightX = boat->m_matrix.up.y;
            f32 rightY = -boat->m_matrix.up.x;
            f32 dotRight = boat->m_vecFrictionMoveSpeed.x * rightX +
                           boat->m_vecFrictionMoveSpeed.y * rightY;
            f32 impulse = -(handling->m_fSuspensionBias * boat->m_fMass * 0.1f *
                            boat->m_fVolumeUnderWater * dotRight * D_004CD110);
            f32 dirX = rightX + 0.3f * boat->m_matrix.up.x;
            f32 dirY = rightY + 0.3f * rightX;
            FUN_00347d20(impulse * dirX, impulse * dirY, 0.0f, boat);
        }

        if (boat->m_nEntityStatus == STATUS_PLAYER) {
            if (FUN_00285fa0(FUN_002852a8(0)) != 0 && boat->m_vehType != 2) {
                f32 forwardSpeed = boat->m_vecFrictionMoveSpeed.x * boat->m_matrix.up.x +
                                   boat->m_vecFrictionMoveSpeed.y * boat->m_matrix.up.y +
                                   boat->m_vecFrictionMoveSpeed.z * boat->m_matrix.up.z;
                if (forwardSpeed > 0.0f) {
                    f32 impulse = -handling->m_fSuspensionLowerLimit * forwardSpeed *
                                  boat->m_fMass * 0.1f * boat->m_fVolumeUnderWater * D_004CD110;
                    FUN_00347d20(impulse * boat->m_matrix.up.x,
                                 impulse * boat->m_matrix.up.y,
                                 impulse * boat->m_matrix.up.z, boat);
                }
            }
        }

        CVectorPad clampedSpeed = boat->m_vecFrictionMoveSpeed;
        if (boat->m_nModelIndex != 0x116) {
            f32 upperX = (1550.0f - boat->m_matrix.pos.x) * 0.01f;
            f32 lowerX = (-2100.0f - boat->m_matrix.pos.x) * 0.01f;
            if (clampedSpeed.x > upperX) {
                clampedSpeed.x = upperX;
            }
            if (clampedSpeed.x < lowerX) {
                clampedSpeed.x = lowerX;
            }
            f32 upperY = (1900.0f - boat->m_matrix.pos.y) * 0.01f;
            f32 lowerY = (-1900.0f - boat->m_matrix.pos.y) * 0.01f;
            if (clampedSpeed.y > upperY) {
                clampedSpeed.y = upperY;
            }
            if (clampedSpeed.y < lowerY) {
                clampedSpeed.y = lowerY;
            }
        }
        FUN_003562c0(boat, &clampedSpeed);

        if (boat->bBoatInWater && !onLand && !separateTurnForce) {
            FUN_001a3650(boat);
        }

        f32 fwdSpeed2D = sqrtf_ps2(boat->m_vecFrictionMoveSpeed.x * boat->m_vecFrictionMoveSpeed.x +
                                   boat->m_vecFrictionMoveSpeed.y * boat->m_vecFrictionMoveSpeed.y);
        if (!((boat->m_nModelIndex == 0x116) && boat->m_fSkimmerThingTimer != 0.0f)) {
            if (!separateTurnForce) {
                f32 turnResX = boatHandling->m_vecTurnRes.x;
                f32 turnResZ = boatHandling->m_vecTurnRes.z;
                if (boat->m_vehType == 2 && fwdSpeed2D > 0.1f) {
                    f32 scale = 1.0f;
                    if (fwdSpeed2D < 0.2f) {
                        scale = (fwdSpeed2D - 0.1f) * 10.0f;
                    }
                    if (FUN_00285fa0(FUN_002852a8(0)) == 0) {
                        turnResZ -= boat->m_vecUnk450.x * scale * 0.09f;
                    } else {
                        turnResZ += scale * 0.09f;
                    }
                    if (turnResZ < 0.1f) {
                        turnResZ = 0.1f;
                    } else if (turnResZ >= 0.99f) {
                        turnResZ = 0.99f;
                    }
                }
                f32 fx = FUN_0044aa28(turnResX, D_004CD110);
                f32 fy = FUN_0044aa28(boatHandling->m_vecTurnRes.y, D_004CD110);
                f32 fz = FUN_0044aa28(turnResZ, D_004CD110);
                CVectorPad turnSpeed = boat->m_vecMoveSpeed;
                f32 localX = boat->m_matrix.right.x * turnSpeed.x +
                             boat->m_matrix.right.y * turnSpeed.y +
                             boat->m_matrix.right.z * turnSpeed.z;
                f32 localY = boat->m_matrix.up.x * turnSpeed.x +
                             boat->m_matrix.up.y * turnSpeed.y +
                             boat->m_matrix.up.z * turnSpeed.z;
                f32 localZ = boat->m_matrix.at.x * turnSpeed.x +
                             boat->m_matrix.at.y * turnSpeed.y +
                             boat->m_matrix.at.z * turnSpeed.z;
                localX *= fx;
                localY *= fy;
                localZ *= fz;
                boat->m_vecMoveSpeed.x = boat->m_matrix.right.x * localX +
                                         boat->m_matrix.up.x * localY +
                                         boat->m_matrix.at.x * localZ;
                boat->m_vecMoveSpeed.y = boat->m_matrix.right.y * localX +
                                         boat->m_matrix.up.y * localY +
                                         boat->m_matrix.at.y * localZ;
                boat->m_vecMoveSpeed.z = boat->m_matrix.right.z * localX +
                                         boat->m_matrix.up.z * localY +
                                         boat->m_matrix.at.z * localZ;
            }
        }

        s32 deltaVolume = (s32)((boat->m_fVolumeUnderWater - boat->m_fPrevVolumeUnderWater) * 10000.0f);
        if (!onLand && boat->bBoatInWater && boat->m_matrix.at.z > 0.0f) {
            f32 splash = (f32)deltaVolume * boatHandling->m_fWaveAudioMult;
            if (200.0f < splash) {
                FUN_002fa458(splash, 1.0f, D_00520D60, boat->m_audioEntityId, 0x18);
                if (boat->m_nEntityStatus == STATUS_PLAYER && 200 < deltaVolume) {
                    f32 strength = ((f32)deltaVolume * 400.0f) / boat->m_fMass + 100.0f;
                    if (strength > 250.0f) {
                        strength = 250.0f;
                    }
                    u32 freq = (u32)(s32)strength & 0xFF;
                    FUN_00283908(FUN_002852a8(0),
                                 (s16)((40000 / (s32)freq) / 3), freq);
                }
            }
        }
        FUN_003f29d8((f32)deltaVolume, boat, &jetColor, &splashColor);

        f32 volume = boat->m_fVolumeUnderWater;
        if (boat->m_fPrevVolumeUnderWater == 0.0f && volume > 0.0f &&
            boat->m_nModelIndex != 0x116) {
            CVectorPad splashPos;
            splashPos.x = boat->m_matrix.pos.x;
            splashPos.y = boat->m_matrix.pos.y;
            splashPos.z = boat->m_matrix.pos.z;
            splashPos.pad = boat->m_matrix.pos.pad;
            CVectorPad splashDir;
            splashDir.x = 0.0f;
            splashDir.y = 0.0f;
            splashDir.z = fwdSpeed2D * 0.25f;
            splashDir.pad = 0.0f;
            f32 waterZ = 0.0f;
            FUN_0026ee50(splashPos.x, splashPos.y, splashPos.z, &waterZ, 1);
            splashPos.z = waterZ;
            FUN_00228f38(0.0f, 7, &splashPos, &splashDir, 0x41, &splashColor, 1);
            volume = boat->m_fVolumeUnderWater;
        }
        boat->m_fPrevVolumeUnderWater = volume;
    }

    if (boat->m_nModelIndex == 0x116 && D_004CD110 > 0.0f) {
        f32 speed = boat->m_fMovingSpeed;
        if (boat->m_nEntityStatus == STATUS_PLAYER) {
            if (speed < 0.22f) {
                boat->m_fMovingSpeed = speed + D_004CD110 * 0.001f;
            }
            FUN_003ea6c8(-9999.99f, -9999.99f, -9999.99f, -9999.99f, boat, 3);
        } else {
            if (D_004CD110 * 0.0005f < speed) {
                boat->m_fMovingSpeed = speed - D_004CD110 * 0.0005f;
            } else {
                boat->m_fMovingSpeed = 0.0f;
            }
        }
    } else if (D_0048A170 != 0) {
        FUN_003ea6c8(-9999.99f, -9999.99f, -9999.99f, -9999.99f, boat, 5);
    }

    if (boat->m_bIsAnchored) {
        CVectorPad velocity;
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = boat->m_vecFrictionMoveSpeed.z;
        velocity.pad = boat->m_vecFrictionMoveSpeed.pad;
        FUN_003562c0(boat, &velocity);

        if (boat->m_fOrientation == -9999.99f) {
            f32 heading = (-boat->m_matrix.up.x == 0.0f && boat->m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : FUN_0044a648(-boat->m_matrix.up.x, boat->m_matrix.up.y);
            boat->m_fOrientation = heading;
        } else {
            f32 heading = (-boat->m_matrix.up.x == 0.0f && boat->m_matrix.up.y == 0.0f)
                              ? 0.0f
                              : FUN_0044a648(-boat->m_matrix.up.x, boat->m_matrix.up.y);
            f32 angle = boat->m_fOrientation - heading;
            f32 c = FUN_0044a0e0(angle);
            f32 s = FUN_0044a2d0(angle);
            f32 rightX = boat->m_matrix.right.x;
            f32 rightY = boat->m_matrix.right.y;
            f32 upX = boat->m_matrix.up.x;
            f32 upY = boat->m_matrix.up.y;
            f32 atX = boat->m_matrix.at.x;
            f32 atY = boat->m_matrix.at.y;
            boat->m_matrix.right.x = c * rightX - s * rightY;
            boat->m_matrix.right.y = s * rightX + c * rightY;
            boat->m_matrix.up.x = c * upX - s * upY;
            boat->m_matrix.up.y = s * upX + c * upY;
            boat->m_matrix.at.x = c * atX - s * atY;
            boat->m_matrix.at.y = s * atX + c * atY;
        }
    }

    FUN_003e86d0(boat);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019fda0);
#endif

#ifdef NON_MATCHING
void FUN_001a3150(void* boat, s32 flag) {
    u8* p = (u8*)boat;
    if (*(s32*)(p + 0x354) != 2) {
        return;
    }
    f32 v = *(f32*)(p + 0x450);
    if (v < 0.0f) {
        *(f32*)(p + 0xc4) = *(f32*)(*(u8**)(p + 0x160) + 0xa4) + v * (*(f32**)(p + 0x420))[0];
        if (flag != 0) {
            FUN_00347e78(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, boat);
        }
    } else {
        *(f32*)(p + 0xc4) = *(f32*)(*(u8**)(p + 0x160) + 0xa4) + v * (*(f32**)(p + 0x420))[1];
        if (flag != 0) {
            FUN_00347e78(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, boat);
        }
    }
    f32* pHandling = *(f32**)(p + 0x420);
    *(f32*)(p + 0xc0) = -(*(f32*)(*(u8**)(p + 0x160) + 0xa0) + *(f32*)(p + 0x454) * pHandling[2]);
    if (flag != 0) {
        FUN_00347e78(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, boat);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3150);
#endif

#ifdef NON_MATCHING
void FUN_001a3498(CBoat* self, const CVectorPad* pos) {
    FUN_0018fa50(self, 2);
    FUN_00472688(pos->x, pos->y, pos->z, self);
    CVectorPad savedPos = self->m_matrix.pos;
    f32 cx = FUN_0044a0e0(0.0f);
    f32 sx = FUN_0044a2d0(0.0f);
    f32 cy = FUN_0044a0e0(0.0f);
    f32 sy = FUN_0044a2d0(0.0f);
    f32 cz = FUN_0044a0e0(0.0f);
    f32 sz = FUN_0044a2d0(0.0f);
    self->m_matrix.pos.x = 0.0f;
    self->m_matrix.right.x = cz * cy - sz * sx * sy;
    self->m_matrix.right.y = sz * cy + cz * sx * sy;
    self->m_matrix.right.z = -cx * sy;
    self->m_matrix.up.x = -sz * cx;
    self->m_matrix.up.y = cz * cx;
    self->m_matrix.up.z = sx;
    self->m_matrix.at.x = cz * sy + sz * sx * cy;
    self->m_matrix.at.y = sz * sy - cz * sx * cy;
    self->m_matrix.at.z = cx * cy;
    self->m_matrix.pos.x = savedPos.x;
    self->m_matrix.pos.y = savedPos.y;
    self->m_matrix.pos.z = savedPos.z;
    FUN_00356288(0.0f, 0.0f, 0.0f, self);
    self->m_vecMoveSpeed.x = 0.0f;
    self->m_vecMoveSpeed.y = 0.0f;
    self->m_vecMoveSpeed.z = 0.0f;
    self->m_vecMoveSpeed.pad = savedPos.pad;
    FUN_0018f8f8(self);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3498);
#endif
#ifdef NON_MATCHING
static inline f32 ClampWaterResistanceFactor(f32 value) {
    if (value < 0.001f) {
        return 0.001f;
    }
    if (value > 0.99f) {
        return 0.99f;
    }
    return value;
}

// Logic-verified against SLUS_215.90 (CBoat::ApplyWaterResistance)
void FUN_001a3650(CBoat* boat) {
    tHandlingData* handling = (tHandlingData*)boat->m_pHandlingData;
    tBoatHandlingData* boatHandling = (tBoatHandlingData*)boat->m_pHandling168;

    f32 resistance = handling->m_fSuspensionForceLevel * boat->m_fVolumeUnderWater * 0.001f *
                     boat->m_fVolumeUnderWater * boat->m_fMass;
    if (boat->m_nModelIndex == 0x116) {
        resistance *= D_004864A0;
    }

    f32 fwdSpeed = DotProduct(boat->m_vecFrictionMoveSpeed, boat->m_matrix.up);
    f32 magic = 1.0f / fabsf_ps2((fwdSpeed * fwdSpeed + 0.05f) * resistance + 1.0f);
    f32 upZ = boat->m_matrix.at.z;

    f32 factorX = boatHandling->m_vecMoveRes.x;
    if (boat->m_vehType == 2) {
        f32 loss = boat->m_vecUnk450.x * 0.2f;
        void* pad = FUN_002852a8(0);
        if (FUN_00285fa0(pad) == 0) {
            factorX -= loss;
        } else {
            factorX -= -0.2f;
        }
        factorX = ClampWaterResistanceFactor(factorX);
    }
    factorX = ClampWaterResistanceFactor(factorX + (1.0f - factorX) * (1.0f - upZ));

    f32 factorZ = boatHandling->m_vecMoveRes.z;
    factorZ = ClampWaterResistanceFactor(
        factorZ + (1.0f - factorZ) * fabsf_ps2(boat->m_matrix.up.z));

    if (boat->m_nEntityStatus == 4 || boat->m_nEntityStatus == 5) {
        magic *= 0.97f;
    }

    f32 halfTimeStep = D_004CD110 * 0.5f;
    f32 fx = FUN_0044aa28(magic * factorX, halfTimeStep);
    f32 fy = FUN_0044aa28(magic * boatHandling->m_vecMoveRes.y, halfTimeStep);
    f32 fz = FUN_0044aa28(magic * factorZ, halfTimeStep);

    f32 localX = DotProduct(boat->m_matrix.right, boat->m_vecFrictionMoveSpeed) * fx;
    f32 localY = DotProduct(boat->m_matrix.up, boat->m_vecFrictionMoveSpeed) * fy;
    f32 localZ = DotProduct(boat->m_matrix.at, boat->m_vecFrictionMoveSpeed) * fz;

    CVectorPad newSpeed;
    newSpeed.x = boat->m_matrix.right.x * localX + boat->m_matrix.up.x * localY +
                 boat->m_matrix.at.x * localZ;
    newSpeed.y = boat->m_matrix.right.y * localX + boat->m_matrix.up.y * localY +
                 boat->m_matrix.at.y * localZ;
    newSpeed.z = boat->m_matrix.right.z * localX + boat->m_matrix.up.z * localY +
                 boat->m_matrix.at.z * localZ;
    newSpeed.pad = 0.0f;

    f32 forceScale = boat->m_fMass * boat->m_vecFrictionMoveSpeed.y * (fy - 1.0f);
    CVectorPad force;
    force.x = forceScale * boat->m_matrix.up.x;
    force.y = forceScale * boat->m_matrix.up.y;
    force.z = forceScale * boat->m_matrix.up.z;
    force.pad = 0.0f;

    CVectorPad point;
    point.x = -boat->m_matrix.at.x;
    point.y = -boat->m_matrix.at.y;
    point.z = -boat->m_matrix.at.z;
    point.pad = 0.0f;

    FUN_00347e78(force.x, force.y, force.z, point.x, point.y, point.z, boat);

    newSpeed.z *= fz;
    FUN_003562c0(boat, &newSpeed);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3650);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::BlowUpCar)
void FUN_001a3ac8(CBoat* boat, CEntity* culprit) {
    if (!boat->m_bCanBeDamaged) {
        return;
    }
    if (boat->m_nEntityStatus == STATUS_WRECKED) {
        return;
    }

    CVectorPad launchSpeed;
    launchSpeed.x = boat->m_vecFrictionMoveSpeed.x + FUN_004080b8() * 0.26f - 0.13f;
    launchSpeed.y = boat->m_vecFrictionMoveSpeed.y + FUN_004080b8() * 0.26f - 0.13f;
    launchSpeed.z = boat->m_vecFrictionMoveSpeed.z + 0.2f;
    FUN_003562c0(boat, &launchSpeed);

    CVectorPad moveSpeed;
    moveSpeed.x = boat->m_vecMoveSpeed.x + FUN_004080b8() * 0.26f - 0.13f;
    moveSpeed.y = boat->m_vecMoveSpeed.y + FUN_004080b8() * 0.26f - 0.13f;
    moveSpeed.z = boat->m_vecMoveSpeed.z + FUN_004080b8() * 0.26f - 0.13f;
    boat->m_vecMoveSpeed = moveSpeed;

    boat->m_fHealth = 0.0f;
    boat->m_nBombTimer = 0;
    boat->m_nEntityStatus = STATUS_WRECKED;
    boat->m_bFlag21 = 1;

    FUN_00376a28(0.7f, boat->m_matrix.pos.x, boat->m_matrix.pos.y, boat->m_matrix.pos.z,
                 &TheCamera);
    FUN_003e9568(boat, culprit);

    tHandlingData* handling = (tHandlingData*)boat->m_pHandlingData;
    boat->m_bEngineOn = 0;
    boat->m_bLightsOn = 0;
    boat->m_fPercentSubmerged = handling->m_fBuoyancy * 0.5f;
    FUN_003ea0e0(boat, 0);
    FUN_002e1140(boat, culprit, 5, &boat->m_matrix.pos, 0, 1, 1, 0);
    FUN_002aa058(boat);

    f32 red = gTimeCycle->m_fCurrentAmbientRed_Obj +
              gTimeCycle->m_fCurrentDirectionalRed * 0.5f;
    f32 green = gTimeCycle->m_fCurrentAmbientGreen_Obj +
                gTimeCycle->m_fCurrentDirectionalGreen * 0.5f;
    f32 blue = gTimeCycle->m_fCurrentAmbientBlue_Obj +
               gTimeCycle->m_fCurrentDirectionalBlue * 0.5f;
    s32 alpha = (s32)((FUN_00443bc8(FUN_00408058(), 0x20) << 1) >> 32) + 0x80;
    u32 color = ((u32)(s32)(red * 114.75f) & 0xFF) |
                (((u32)(s32)(green * 114.75f) & 0xFF) << 8) |
                (((u32)(s32)(blue * 114.75f) & 0xFF) << 16) |
                (((u32)alpha & 0xFF) << 24);

    CVectorPad smokePos = boat->m_matrix.pos;
    CVectorPad smokeVel;
    smokeVel.x = 0.0f;
    smokeVel.y = 0.0f;
    smokeVel.z = FUN_004080b8() * 0.3f + 0.15f;
    FUN_00228f38(0.0f, 7, &smokePos, &smokeVel, 0x4B, &color, 1);

    u32 now = D_004CD104;
    u32 fireTime = now + 0x3C;
    u32 splashTime = now + 0x12C;

    CVectorPad sideOffset;
    sideOffset.x = boat->m_matrix.up.y;
    sideOffset.y = -boat->m_matrix.up.x;
    sideOffset.z = 0.0f;

    CVectorPad smokePos2;
    smokePos2.x = smokePos.x + sideOffset.x;
    smokePos2.y = smokePos.y + sideOffset.y;
    smokePos2.z = smokePos.z + sideOffset.z;
    FUN_00228f38(0.0f, 7, &smokePos2, &smokeVel, 0x4B, &color, 1);

    smokePos2.x = smokePos.x - sideOffset.x;
    smokePos2.y = smokePos.y - sideOffset.y;
    smokePos2.z = smokePos.z - sideOffset.z;
    FUN_00228f38(0.0f, 7, &smokePos2, &smokeVel, 0x4B, &color, 1);

    FUN_002fa458(0.0f, 1.0f, D_00520D60, boat->m_audioEntityId, 0xA5);

    u32 effectColor = 0;
    if (fireTime != 0 && D_004CD104 >= fireTime) {
        CVectorPad firePos = boat->m_matrix.pos;
        f32 groundZ = 0.0f;
        if (FUN_0026ee50(firePos.x, firePos.y, firePos.z, &groundZ, 0) != 0) {
            firePos.z = groundZ;
        }
        if (firePos.z != 0.0f) {
            firePos.z += 1.0f;
            for (s32 i = 0; i < 3; i++) {
                CVectorPad p = firePos;
                p.x += -2.5f + 5.0f * FUN_004080b8();
                p.y += -2.5f + 5.0f * FUN_004080b8();
                CVectorPad vel;
                vel.x = 0.0f;
                vel.y = 0.0f;
                vel.z = 0.1f;
                FUN_001e9078(0.0f, 0x25, &p, &vel, 0, &effectColor, 0, 0, 0);
            }
        }
    }

    if (splashTime != 0 && D_004CD104 >= splashTime) {
        CVectorPad splashPos = boat->m_matrix.pos;
        f32 waterZ = 0.0f;
        if (FUN_0026ee50(splashPos.x, splashPos.y, splashPos.z, &waterZ, 0) != 0) {
            splashPos.z = waterZ;
        }
        if (splashPos.z >= 0.0f) {
            CVectorPad dir;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 0.1f;
            splashPos.z += 0.1f;
            FUN_00228f38(6.5f, 9, &splashPos, &dir, 0x9C4, &effectColor, 1);
        }
    }

    RwFrame* movingNode = (RwFrame*)boat->m_aBoatNodes[1];
    if (movingNode == NULL) {
        return;
    }

    RwObject* atomic = NULL;
    FUN_001b47a0(movingNode, (void*)func_0019C1E8, &atomic);
    if (atomic == NULL) {
        return;
    }

    CObject* obj = new CObject();
    if (obj == NULL) {
        return;
    }
    ((void (*)(CEntity*, s32))((void**)obj->m_vtable)[0x20 / 4])(obj, 0x13B);
    obj->RefModelInfo(boat->m_nModelIndex);

    u32* srcMtx = (u32*)FUN_001b50b0(movingNode);
    u8* rwMtx = (u8*)FUN_001b46b0();
    atomic = (RwObject*)FUN_0039e3f8((s32)atomic, 0);
    u32* dstMtx = (u32*)(rwMtx + 0x10);
    for (s32 i = 0; i < 16; i++) {
        dstMtx[i] = srcMtx[i];
    }
    FUN_0039fb38((s32)atomic, rwMtx);
    FUN_0036ebd8((s32)atomic, 0);
    FUN_002e56d8((s32)atomic, 0);
    obj->AttachToRwObject(atomic);

    obj->m_bFlag44 = 1;
    obj->m_bFlag11 = 0;
    obj->m_bIsPickup = 0;
    obj->ObjectCreatedBy = TEMP_OBJECT;
    obj->m_fMass = 10.0f;
    obj->m_fTurnMass = 25.0f;
    obj->m_fAirResistance = 0.99f;
    obj->m_fElasticity = 0.1f;
    obj->m_fPercentSubmerged = 10.0f * 0.008f / 0.75f;
    CObject::nNoTempObjects++;
    obj->m_nEndOfLifeTime = D_004CD104 + 20000;

    CVectorPad objSpeed = boat->m_vecFrictionMoveSpeed;
    if (boat->m_matrix.at.z > 0.0f) {
        objSpeed.z = 0.3f;
    } else {
        objSpeed.z = 0.0f;
    }
    FUN_003562c0(obj, &objSpeed);

    CVectorPad objMoveSpeed;
    objMoveSpeed.x = boat->m_vecMoveSpeed.x * 2.0f;
    objMoveSpeed.y = boat->m_vecMoveSpeed.y * 2.0f;
    objMoveSpeed.z = boat->m_vecMoveSpeed.z * 2.0f;
    obj->m_vecMoveSpeed = objMoveSpeed;
    obj->m_vecMoveSpeed.x = 0.5f;

    CVectorPad dist;
    dist.x = obj->m_matrix.pos.x - boat->m_matrix.pos.x;
    dist.y = obj->m_matrix.pos.y - boat->m_matrix.pos.y;
    dist.z = obj->m_matrix.pos.z - boat->m_matrix.pos.z;
    dist.Normalise();
    if (boat->m_matrix.at.z > 0.0f) {
        dist.x += boat->m_matrix.at.x;
        dist.y += boat->m_matrix.at.y;
        dist.z += boat->m_matrix.at.z;
    }
    obj->m_matrix.pos.x += dist.x;
    obj->m_matrix.pos.y += dist.y;
    obj->m_matrix.pos.z += dist.z;
    FUN_0018f8f8(obj);

    atomic = NULL;
    FUN_001b47a0(movingNode, (void*)func_0019C1E8, &atomic);
    if (atomic != NULL) {
        atomic->flags = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3ac8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_001a4548(CBoat* boat, CPed* ped, s32 door) {
    u32 task = 0;
    CPed* targetPed = NULL;

    if (boat->m_vehType != 2) {
        if (D_0048F048 == 0) {
            FUN_0046fe00();
        }
        u32 anim = FUN_00346898(boat, 0);
        task = FUN_00224fd0(D_0048F048, (u32)ped->m_pRwObject,
                            (u32)boat->m_nUnk460, anim);
        FUN_00219418(ped, task);
        FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
        return;
    }

    if (boat->m_nEntityStatus != 4) {
        if (ped->m_vehDoor == 0x14) {
            CPed* driver = (CPed*)boat->m_pDriver;
            if (driver->m_nPedState == 0x37 &&
                (driver->m_nPedFlags0 & 0x4000000000000ULL) == 0) {
                if (D_0048F048 == 0) {
                    FUN_0046fe00();
                }
                task = FUN_00225148(6.0f, D_0048F048, (u32)ped->m_pRwObject,
                                    (u32)boat->m_nUnk460, 0xC4);
                FUN_00219418(ped, task);
                FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
                targetPed = (CPed*)boat->m_pDriver;
            } else {
                FUN_003021c0(ped);
            }
            goto tail;
        }
        if ((u32)(door - 2) < 2) {
            CPed* driver = (CPed*)boat->m_pDriver;
            if (driver == NULL) {
                if (door == 2) {
                    goto shared_anim_index1;
                }
                goto shared_anim_index0;
            }
            if (driver->m_nPedState == 0x37 &&
                (driver->m_nPedFlags0 & 0x4000000000000ULL) == 0) {
                if (door == 2) {
                    if (D_0048F048 == 0) {
                        FUN_0046fe00();
                    }
                    task = FUN_00224fd0(D_0048F048, (u32)ped->m_pRwObject, 0, 0x76);
                    FUN_00219418(ped, task);
                } else {
                    if (D_0048F048 == 0) {
                        FUN_0046fe00();
                    }
                    task = FUN_00224fd0(D_0048F048, (u32)ped->m_pRwObject, 0, 0x77);
                    FUN_00219418(ped, task);
                }
                FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd668, ped);
                targetPed = (CPed*)boat->m_pDriver;
                boat->m_nGettingInFlags = -1;
            } else {
                FUN_003021c0(ped);
            }
            goto tail;
        }
        {
            if (FUN_003f3968(boat, 0) == NULL) {
                if (door == 4) {
                    if (D_0048F048 == 0) {
                        FUN_0046fe00();
                    }
                    u32 anim = FUN_00346898(boat, 1);
                    task = FUN_00224fd0(D_0048F048, (u32)ped->m_pRwObject,
                                        (u32)boat->m_nUnk460, anim);
                    FUN_00219418(ped, task);
                    goto passenger_null_attach;
                } else {
                    if (D_0048F048 == 0) {
                        FUN_0046fe00();
                    }
                    u32 anim = FUN_00346898(boat, 0);
                    task = FUN_00224fd0(D_0048F048, (u32)ped->m_pRwObject,
                                        (u32)boat->m_nUnk460, anim);
                    FUN_00219418(ped, task);
                }
            passenger_null_attach:
                FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);
            } else if (((CPed*)FUN_003f3968(boat, 0))->m_nPedState == 0x37 &&
                       (((CPed*)FUN_003f3968(boat, 0))->m_nPedFlags0 & 0x4000000000000ULL) == 0) {
                if (door == 4) {
                    if (D_0048F048 == 0) {
                        FUN_0046fe00();
                    }
                    task = FUN_00224fd0(D_0048F048, (u32)ped->m_pRwObject, 0, 0x76);
                    FUN_00219418(ped, task);
                } else {
                    if (D_0048F048 == 0) {
                        FUN_0046fe00();
                    }
                    task = FUN_00224fd0(D_0048F048, (u32)ped->m_pRwObject, 0, 0x77);
                    FUN_00219418(ped, task);
                }
                FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd668, ped);
                targetPed = (CPed*)FUN_003f3968(boat, 0);
                boat->m_nGettingInFlags = -1;
            } else {
                FUN_003021c0(ped);
            }
            goto tail;
        }
    } else {
        if (ped->m_vehDoor == 0x14) {
            if (D_0048F048 == 0) {
                FUN_0046fe00();
            }
            task = FUN_00225148(6.0f, D_0048F048, (u32)ped->m_pRwObject,
                                (u32)boat->m_nUnk460, 0xC4);
            goto assign_2fd838;
        }
        if (door == 2 || door == 4) {
            goto shared_anim_index1;
        }
        goto shared_anim_index0;
    }

shared_anim_index1:
    if (D_0048F048 == 0) {
        FUN_0046fe00();
    }
    {
        u32 anim = FUN_00346898(boat, 1);
        task = FUN_00224fd0(D_0048F048, (u32)ped->m_pRwObject,
                            (u32)boat->m_nUnk460, anim);
    }
assign_2fd838:
    FUN_00219418(ped, task);
    goto attach_2fd838;

shared_anim_index0:
    if (D_0048F048 == 0) {
        FUN_0046fe00();
    }
    {
        u32 anim = FUN_00346898(boat, 0);
        task = FUN_00224fd0(D_0048F048, (u32)ped->m_pRwObject,
                            (u32)boat->m_nUnk460, anim);
    }
    FUN_00219418(ped, task);

attach_2fd838:
    FUN_0018ece8(FUN_00219438(ped), (void*)FUN_002fd838, ped);

tail:
    if (targetPed != NULL) {
        FUN_00300818(targetPed, boat, ped->m_vehDoor, 0);
        if (FUN_0020c320(targetPed) != 0) {
            FUN_00307550(targetPed, ped);
        }
        if (ped->m_nPedType == 6 && targetPed == (CPed*)FUN_0024a430() &&
            boat->m_vehType == 6) {
            ped->m_nUnk91C = 1;
        }
        if (targetPed == (CPed*)boat->m_pDriver && FUN_003f3968(boat, 0) != NULL) {
            FUN_00300818(FUN_003f3968(boat, 0), boat, 0xB, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a4548);
#endif

void FUN_001a4b20(void* boat) {
    u8* p = (u8*)boat;
    u8* driver = *(u8**)(p + 0x384);
    if (driver == NULL) {
        return;
    }
    s32 type = *(s32*)(driver + 0x8c4);
    if (type != 0x37) {
        return;
    }
    f32 dir[2];
    CVector* srcVec = (CVector*)(p + 0x140);
    CVector vec;
    vec.x = -srcVec->x;
    vec.y = -srcVec->y;
    vec.z = -srcVec->z;
    dir[0] = vec.x;
    dir[1] = vec.y;
    s32 piece = FUN_001fbbf0(driver, dir);
    u8* driver2 = *(u8**)(p + 0x384);
    if (driver2 != NULL && *(s32*)(driver2 + 0x8c4) == type) {
        FUN_003f0a58(boat, 0x2a, (u32)piece & 0xff, driver2, 0);
    }
    void* pass = FUN_003f3968(boat, 0);
    if (pass == NULL) {
        return;
    }
    if (piece == -10) {
        pass = FUN_003f3968(boat, 0);
        piece = FUN_001fbbf0(pass, dir);
    }
    u8* pass2 = (u8*)FUN_003f3968(boat, 0);
    if (pass2 == NULL) {
        return;
    }
    u8* pass2b = (u8*)FUN_003f3968(boat, 0);
    if (*(s32*)(pass2b + 0x8c4) != 0x37) {
        return;
    }
    FUN_003f0a58(boat, 0x2a, (u8)piece, FUN_003f3968(boat, 0), 0);
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_001a4c50(CBoat* boat) {
    f32 damage = (boat->m_fDamageImpulse * 800.0f) / boat->m_fMass;
    if (boat->m_nEntityStatus == 0) {
        damage *= 0.65f;
    } else if (boat->m_nVehicleCreatedBy == 2) {
        damage *= 0.4f;
    }

    if (!boat->m_bCanBeDamaged) {
        return;
    }

    if (boat->m_nEntityStatus == 0) {
        FUN_0028b270();
    }

    CVectorPad damageNormal = boat->DamageNormal();
    f32 dir[2];
    dir[0] = -damageNormal.x;
    dir[1] = -damageNormal.y;

    CPed* driver = (CPed*)boat->m_pDriver;
    if (driver == NULL || driver->m_nPedState != 0x37 || !(D_004864A4 < damage)) {
        return;
    }

    f32 coeff;
    if (0.85f < fabsf_ps2(DotProduct(damageNormal, boat->m_matrix.up))) {
        f32 z = maxf_ps2(damageNormal.z, 0.0f);
        if (z < 0.85f) {
            z = 0.0f;
        }
        coeff = D_004864B0 + D_004864AC * z * z;
    } else {
        coeff = D_004864B0;
    }

    f32 atDot = DotProduct(damageNormal, boat->m_matrix.at);
    f32 posDot = maxf_ps2(atDot, 0.0f);
    f32 negDot = atDot < 0.0f ? atDot : 0.0f;
    damage = damage * ((coeff * fabsf_ps2(DotProduct(damageNormal, boat->m_matrix.up)) +
                        D_004864B4 * fabsf_ps2(DotProduct(damageNormal, boat->m_matrix.right)) +
                        D_004864B8 * posDot) -
                       D_004864BC * negDot);

    if (!(D_004864A8 < damage)) {
        return;
    }

    s32 side = -10;
    driver = (CPed*)boat->m_pDriver;
    if (driver != NULL) {
        side = FUN_001fbbf0(driver, dir);
        if (0.0f < driver->m_fHealth) {
            FUN_001d7940(D_004864C0 * damage, driver, boat->m_pDamageEntity, 0x2A, 0, (u8)side, 0);
        }
        if (driver != NULL && driver->m_nPedState == 0x37) {
            FUN_003f0a58(boat, 0x2A, (u8)side, driver, 0);
        }
    }

    if (FUN_003f3968(boat, 0) == NULL) {
        return;
    }
    if (side == -10) {
        CPed* passenger = (CPed*)FUN_003f3968(boat, 0);
        side = FUN_001fbbf0(passenger, dir);
    }
    CPed* passenger = (CPed*)FUN_003f3968(boat, 0);
    if (0.0f < passenger->m_fHealth) {
        FUN_001d7940(D_004864C0 * damage, FUN_003f3968(boat, 0), boat->m_pDamageEntity, 0x2A, 0, (u8)side, 0);
    }
    if (FUN_003f3968(boat, 0) != NULL && ((CPed*)FUN_003f3968(boat, 0))->m_nPedState == 0x37) {
        FUN_003f0a58(boat, 0x2A, (u8)side, FUN_003f3968(boat, 0), 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a4c50);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::IsRoomForPedToLeaveCar)
s32 FUN_001a5068(CBoat* boat, s32 door, CVectorPad* offset) {
    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    colPoint.m_vecPosition.x = 0.0f;
    colPoint.m_vecPosition.y = 0.0f;
    colPoint.m_vecPosition.z = 0.0f;

    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(boat->m_nModelIndex);
    CVectorPad seatPos;
    if (door == 9 || door == 11) {
        seatPos = mi->m_positions[5];
    } else {
        seatPos = mi->GetFrontSeatPosn();
    }
    if ((u32)(door - 10) < 2) {
        seatPos.x = -seatPos.x;
    }
    seatPos = boat->m_matrix * seatPos;

    CVectorPad doorPos;
    FUN_00303800(&doorPos, boat, door, 0);
    if (offset != NULL) {
        CVectorPad off = *offset;
        if ((u32)(door - 8) < 2) {
            off.x = -off.x;
        }
        CVectorPad rotated = Multiply3x3(boat->m_matrix, off);
        doorPos.x += rotated.x;
        doorPos.y += rotated.y;
        doorPos.z += rotated.z;
    }
    if (boat->m_matrix.at.z < 0.0f) {
        seatPos.z += 0.5f;
        doorPos.z += 0.5f;
    }

    CVectorPad diff;
    diff.x = doorPos.x - seatPos.x;
    diff.y = doorPos.y - seatPos.y;
    diff.z = doorPos.z - seatPos.z;

    doorPos.z += 0.5f;
    f32 length = sqrtf_ps2(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    f32 scale = (length + 0.6f) / length;
    CVectorPad pedPos;
    pedPos.x = seatPos.x + diff.x * scale;
    pedPos.y = seatPos.y + diff.y * scale;
    pedPos.z = seatPos.z + diff.z * scale;

    if (CWorld::GetIsLineOfSightClear(&seatPos, &pedPos, 1, 0, 0, 1, 0, 0, 0, 1) == 0) {
        return 0;
    }
    if (FUN_00197908(0.6f, &doorPos, boat, 1, 1, 0, 1, 0, 0, 0, 1) != 0) {
        return 0;
    }

    s32 hitRoof = CWorld::ProcessVerticalLine(1000.0f, &doorPos, &colPoint, &hitEntity,
                                              1, 0, 0, 1, 0, 0, NULL, 1);
    f32 roofZ = colPoint.m_vecPosition.z;
    if (hitRoof != 0 && doorPos.z < roofZ && roofZ < doorPos.z + 0.6f) {
        return 0;
    }

    f32 groundZ = 0.0f;
    if (!boat->m_bIsInWater) {
        if (CWorld::ProcessVerticalLine(-1000.0f, &doorPos, &colPoint, &hitEntity,
                                        1, 0, 0, 1, 0, 0, NULL, 1) == 0) {
            return 0;
        }
        groundZ = colPoint.m_vecPosition.z;
    } else {
        FUN_0026ee50(doorPos.x, doorPos.y, doorPos.z, &groundZ, 0);
    }

    if (roofZ != 0.0f && roofZ < groundZ) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a5068);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CBoat::VehicleDamage / fire & smoke processing)
void FUN_001a5648(f32 damage, CBoat* boat) {
    if (!boat->m_bCanBeDamaged) {
        return;
    }
    if (boat->m_bCollisionProof) {
        return;
    }
    if (boat->m_nEntityStatus != STATUS_PLAYER && boat->m_bOnlyDamagedByPlayer &&
        boat->m_pDamageEntity != (CEntity*)FUN_0024a430() &&
        boat->m_pDamageEntity != (CEntity*)FUN_0024a2d0()) {
        return;
    }

    if (damage == 0.0f) {
        tHandlingData* handling = (tHandlingData*)boat->m_pHandlingData;
        damage = boat->m_fDamageImpulse * handling->m_fCollisionDamageMultiplier;
    }

    if (boat->m_nEntityStatus == STATUS_PLAYER && damage > 50.0f) {
        f32 freqValue = damage * 800.0f / boat->m_fMass + 100.0f;
        if (freqValue > 250.0f) {
            freqValue = 250.0f;
        }
        u32 freq = (u32)(s32)freqValue & 0xFF;
        CPad* pad = CPad::GetPad(0);
        FUN_00283908(pad, (s16)(40000 / freq), freq);
    }

    if (damage > 25.0f) {
        if (boat->m_nEntityStatus != STATUS_WRECKED) {
            f32 prevHealth = boat->m_fHealth;
            if (prevHealth >= 250.0f) {
                if (boat->m_nEntityStatus == STATUS_PLAYER && FUN_0028b270() >= 100.0f) {
                    damage *= 0.5f;
                }

                if ((void*)boat == FUN_0024a2d0()) {
                    f32 scale = boat->m_bTakeLessDamage ? 0.16666667f : 0.5f;
                    boat->m_fHealth -= (damage - 25.0f) * scale;
                } else {
                    if (damage > 60.0f && boat->m_pDriver != NULL) {
                        FUN_00174a90(boat->m_pDriver, 0x91);
                    }
                    f32 scale = boat->m_bTakeLessDamage ? 0.083333336f : 0.25f;
                    boat->m_fHealth -= (damage - 25.0f) * scale;

                    if (boat->m_bIsLawEnforcer &&
                        FUN_0024a2d0() != NULL &&
                        boat->m_pDamageEntity == (CEntity*)FUN_0024a2d0() &&
                        boat->m_nEntityStatus != STATUS_ABANDONED &&
                        boat->m_vecFrictionMoveSpeed.MagnitudeSqr() <=
                            ((CVehicle*)FUN_0024a2d0())->m_vecFrictionMoveSpeed.MagnitudeSqr() &&
                        ((CVehicle*)FUN_0024a2d0())->m_vecFrictionMoveSpeed.MagnitudeSqr() > 0.1f) {
                        FUN_002379e0(FUN_0024a430(), 1);
                    }
                }

                if (boat->m_fHealth <= 0.0f && prevHealth > 0.0f) {
                    boat->m_fHealth = 1.0f;
                    boat->m_pSetOnFireEntity = boat->m_pDamageEntity;
                }
            }
        }
    }

    if (boat->m_vehType == 2) {
        FUN_001a4c50(boat);
    }

    if (boat->m_fHealth <= 460.0f && boat->m_nEntityStatus != STATUS_WRECKED &&
        fabsf_ps2(boat->m_matrix.pos.x - TheCamera.GetPosition().x) < 200.0f &&
        fabsf_ps2(boat->m_matrix.pos.y - TheCamera.GetPosition().y) < 200.0f) {
        f32 speedSq = boat->m_vecFrictionMoveSpeed.MagnitudeSqr();
        CVectorPad smokeDir;
        smokeDir.x = boat->m_vecFrictionMoveSpeed.x * 0.8f;
        smokeDir.y = boat->m_vecFrictionMoveSpeed.y * 0.8f;
        smokeDir.z = boat->m_vecFrictionMoveSpeed.z * 0.8f;
        smokeDir.pad = 0.0f;

        CVectorPad smokePos;
        switch (boat->m_nModelIndex) {
        case 0xD6:
            smokePos = CVectorPad(-2.1f, -2.0f, 0.6f);
            smokeDir.x -= boat->m_matrix.right.x * 0.07f;
            smokeDir.y -= boat->m_matrix.right.y * 0.07f;
            smokeDir.z -= boat->m_matrix.right.z * 0.07f;
            break;
        case 0xD7:
        case 0x101:
        case 0x102:
            smokePos = CVectorPad(0.4f, -2.4f, 0.8f);
            smokeDir.x += boat->m_matrix.right.x * 0.05f;
            smokeDir.y += boat->m_matrix.right.y * 0.05f;
            smokeDir.z += boat->m_matrix.right.z * 0.05f;
            smokeDir.z += boat->m_vecFrictionMoveSpeed.z * 0.2f;
            break;
        case 0xE9:
            smokePos = CVectorPad(0.0f, 1.1f, 0.5f);
            smokeDir.x -= boat->m_matrix.right.x * 0.08f;
            smokeDir.y -= boat->m_matrix.right.y * 0.08f;
            smokeDir.z -= boat->m_matrix.right.z * 0.08f;
            break;
        case 0x108:
            smokePos = CVectorPad(0.0f, -3.5f, 0.5f);
            smokeDir.x += boat->m_matrix.right.x * 0.05f;
            smokeDir.y += boat->m_matrix.right.y * 0.05f;
            smokeDir.z += boat->m_matrix.right.z * 0.05f;
            smokeDir.z += boat->m_vecFrictionMoveSpeed.z * 0.2f;
            break;
        case 0x115:
            smokePos = CVectorPad(0.2f, -3.5f, 0.8f);
            smokeDir.x += boat->m_matrix.right.x * 0.05f;
            smokeDir.y += boat->m_matrix.right.y * 0.05f;
            smokeDir.z += boat->m_matrix.right.z * 0.05f;
            smokeDir.z += boat->m_vecFrictionMoveSpeed.z * 0.2f;
            break;
        default:
            smokePos = CVectorPad(-1.5f, -0.5f, 1.2f);
            smokeDir.x -= boat->m_matrix.right.x * 0.08f;
            smokeDir.y -= boat->m_matrix.right.y * 0.08f;
            smokeDir.z -= boat->m_matrix.right.z * 0.08f;
            break;
        }

        smokePos = boat->m_matrix * smokePos;

        if (boat->m_fHealth < 250.0f) {
            CVectorPad flameVel;
            flameVel.x = 0.0f;
            flameVel.y = 0.0f;
            flameVel.z = FUN_004080b8() * 0.07875f + 0.01125f;
            flameVel.pad = 0.0f;
            FUN_001e9040(0.9f, 0x1B, &smokePos, &flameVel, 0, 0, 0, 0, 0);

            CVectorPad smokePos2 = smokePos;
            smokePos2.x += FUN_004080b8() * 1.125f - 0.5625f;
            smokePos2.y += FUN_004080b8() * 1.125f - 0.5625f;
            smokePos2.z += FUN_004080b8() * 1.6875f + 0.5625f;
            CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
            FUN_001e9040(0.0f, 0x38, &smokePos2, &zeroVel, 0, 0, 0, 0, 0);

            boat->m_fDamage += (f32)FUN_0030c984(D_004CD110 * 20.0f);
            if (boat->m_fDamage > 5000.0f) {
                ((void (*)(CBoat*, CEntity*, s32))((void**)boat->m_vtable)[0xA8 / 4])(
                    boat, boat->m_pSetOnFireEntity, 0);
            }
        }

        if (speedSq < 0.25f && (((u64)boat->m_nRandomSeed + (u32)D_004CD124) & 1) != 0) {
            FUN_001e9040(0.0f, 0x21, &smokePos, &smokeDir, 0, 0, 0, 0, 0);
        }
        if (speedSq < 0.25f && boat->m_fHealth <= 390.0f) {
            smokeDir.x *= 1.25f;
            smokeDir.y *= 1.25f;
            smokeDir.z *= 1.25f;
            FUN_001e9040(0.0f, 0x37, &smokePos, &smokeDir, 0, 0, 0, 0, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a5648);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_001A5FDC);
INCLUDE_ASM("asm/nonmatchings/world2", func_001A6250);

void FUN_001a6258(f32* col) {
    s32 r = FUN_0030c984(col[0] * (D_004864F8 * 255.0f));
    s32 g = FUN_0030c984(col[1] * (D_004864F8 * 255.0f));
    s32 b = FUN_0030c984(col[2] * (D_004864F8 * 255.0f));
    D_004E5C08 = r * 0x10000 + g * 0x100 + b;
}

INCLUDE_ASM("asm/nonmatchings/world2", func_001A6300);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (SetLightsWithTimeOfDayColour)
void FUN_001a6310(void) {
    if (D_004864D0 != NULL) {
        if (D_0048653C == 0) {
            D_004E5BB8.red = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientRed * D_004878A0;
            D_004E5BB8.green = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientGreen * D_004878A0;
            D_004E5BB8.blue = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientBlue * D_004878A0;
        } else {
            D_004E5BB8.red = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientRed_Bl * D_004878A0;
            D_004E5BB8.green = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientGreen_Bl * D_004878A0;
            D_004E5BB8.blue = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientBlue_Bl * D_004878A0;
        }
        if (D_0048653C == 0) {
            D_004E5BC8.red = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientRed_Obj * D_004878A0;
            D_004E5BC8.green = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientGreen_Obj * D_004878A0;
            D_004E5BC8.blue = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientBlue_Obj * D_004878A0;
        } else {
            D_004E5BC8.red = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientRed_Obj_Bl * D_004878A0;
            D_004E5BC8.green = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientGreen_Obj_Bl * D_004878A0;
            D_004E5BC8.blue = ((CTimeCycle*)D_00486838)->m_fCurrentAmbientBlue_Obj_Bl * D_004878A0;
        }
        if (D_004CD2E0 != 0 && FUN_0040d478() == 0) {
            D_004E5BC8.red = 1.0f;
            D_004E5BC8.green = 1.0f;
            D_004E5BC8.blue = 1.0f;
            D_004E5BB8.red = 1.0f;
            D_004E5BB8.green = 1.0f;
            D_004E5BB8.blue = 1.0f;
        }
        FUN_001a6258(&D_004E5BB8.red);
        *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BB8;
    }
    if (D_004864D4 != NULL) {
        D_004E5BD8.red = ((CTimeCycle*)D_00486838)->m_fCurrentDirectionalRed * D_004878A0;
        D_004E5BD8.green = ((CTimeCycle*)D_00486838)->m_fCurrentDirectionalGreen * D_004878A0;
        D_004E5BD8.blue = ((CTimeCycle*)D_00486838)->m_fCurrentDirectionalBlue * D_004878A0;
        *(RwRGBAReal*)(D_004864D4 + 0x18) = D_004E5BD8;

        CVectorPad zAxis(0.0f, 0.0f, 1.0f);
        CVectorPad tangent = CrossProduct(
            zAxis,
            ((CTimeCycle*)D_00486838)->m_vecDir[((CTimeCycle*)D_00486838)->m_nCurrentStoredValue]);
        tangent.Normalise();
        CVectorPad right = CrossProduct(
            tangent,
            ((CTimeCycle*)D_00486838)->m_vecDir[((CTimeCycle*)D_00486838)->m_nCurrentStoredValue]);
        CMatrix mat;
        mat.at.x = -((CTimeCycle*)D_00486838)->m_vecDir[((CTimeCycle*)D_00486838)->m_nCurrentStoredValue].x;
        mat.at.y = -((CTimeCycle*)D_00486838)->m_vecDir[((CTimeCycle*)D_00486838)->m_nCurrentStoredValue].y;
        mat.at.z = -((CTimeCycle*)D_00486838)->m_vecDir[((CTimeCycle*)D_00486838)->m_nCurrentStoredValue].z;
        mat.right.x = right.x;
        mat.right.y = right.y;
        mat.right.z = right.z;
        mat.up.x = tangent.x;
        mat.up.y = tangent.y;
        mat.up.z = tangent.z;
        FUN_001b48d8(*(void**)(D_004864D4 + 4), &mat, 0);
    }
    if (D_0048F3D0 == 0) {
        FUN_00470fa8();
    }
    u32 brightness = FUN_002af108(D_0048F3D0);
    if (brightness > 0x100) {
        if (D_0048F3D0 == 0) {
            FUN_00470fa8();
        }
        u32 b1 = FUN_002af108(D_0048F3D0);
        f32 factor2 = (f32)b1 * 0.00390625f - 1.0f;
        factor2 = (factor2 + factor2) * 0.6f + 1.0f;

        if (D_0048F3D0 == 0) {
            FUN_00470fa8();
        }
        u32 b2 = FUN_002af108(D_0048F3D0);
        f32 factor3 = (f32)b2 * 0.00390625f - 1.0f;
        factor3 = factor3 * 1.8f + 1.0f;

        f32 v;
        v = D_004E5BC8.red * factor2;
        if (v > 1.0f) v = 1.0f;
        D_004E5BC8.red = v;
        v = D_004E5BC8.green * factor2;
        if (v > 1.0f) v = 1.0f;
        D_004E5BC8.green = v;
        v = D_004E5BC8.blue * factor2;
        if (v > 1.0f) v = 1.0f;
        D_004E5BC8.blue = v;

        v = D_004E5BB8.red * factor3;
        if (v > 1.0f) v = 1.0f;
        D_004E5BB8.red = v;
        v = D_004E5BB8.green * factor3;
        if (v > 1.0f) v = 1.0f;
        D_004E5BB8.green = v;
        v = D_004E5BB8.blue * factor3;
        if (v > 1.0f) v = 1.0f;
        D_004E5BB8.blue = v;

        v = D_004E5BB8.red * factor2;
        if (v > 1.0f) v = 1.0f;
        D_004E5BD8.red = v;
        v = D_004E5BB8.green * factor2;
        if (v > 1.0f) v = 1.0f;
        D_004E5BD8.green = v;
        v = D_004E5BB8.blue * factor2;
        if (v > 1.0f) v = 1.0f;
        D_004E5BD8.blue = v;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6310);
#endif
#ifdef NON_MATCHING
void FUN_001a6920(void) {
    RwRGBAReal col;
    D_004864D0 = FUN_0022c010(FUN_002bd148(0x28), 1);
    D_004864D0[2] = 1;
    col.red = 0.25f;
    col.green = 0.25f;
    col.blue = 0.2f;
    *(RwRGBAReal*)(D_004864D0 + 0x18) = col;

    D_004864D4 = FUN_0022c010(FUN_002bd148(0x28), 0);
    D_004864D4[2] = 1;
    col.red = 1.0f;
    col.green = 0.85f;
    col.blue = 0.45f;
    *(RwRGBAReal*)(D_004864D4 + 0x18) = col;
    FUN_0022c068(2.0f, D_004864D4);
    void* frame = FUN_001b46b0();
    *(void**)(D_004864D4 + 4) = frame;
    f32 dir[3];
    dir[0] = 1.0f;
    dir[1] = 1.0f;
    dir[2] = 0.0f;
    FUN_001b4918(160.0f, frame, dir, 1);

    for (s32 i = 0; i < 3; i++) {
        D_004864D8[i] = FUN_0022c010(FUN_002bd148(0x28), 0);
        D_004864D8[i][2] = 0;
        col.red = 1.0f;
        col.green = 0.5f;
        col.blue = 0.0f;
        *(RwRGBAReal*)(D_004864D8[i] + 0x18) = col;
        FUN_0022c068(2.0f, D_004864D8[i]);
        frame = FUN_001b46b0();
        *(void**)(D_004864D8[i] + 4) = frame;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6920);
#endif

void FUN_001a6b30(f32 val) {
    RwRGBAReal col;
    col.red = val;
    col.green = val;
    col.blue = val;
    *(RwRGBAReal*)(D_004864D0 + 0x18) = col;
    D_004864D4[2] = 0;
}

__asm__(".balign 8\n");
void FUN_001a6b80(f32 r, f32 g, f32 b, f32* dir) {
    f32 maxc = maxf_ps2(g, r);
    s32 strength = (s32)maxf_ps2(b, maxc);
    s32 idx = -1;
    if (D_004864E4 < 3) {
        idx = D_004864E4;
    } else {
        s32 minStrength = strength;
        for (s32 i = 0; i < 3; i++) {
            if (D_004E5C10[i] < minStrength) {
                minStrength = D_004E5C10[i];
                idx = i;
            }
        }
    }
    if (idx >= 0) {
        RwRGBAReal col;
        col.red = r;
        col.green = g;
        col.blue = b;
        *(RwRGBAReal*)(D_004864D8[idx] + 0x18) = col;
        u8* frame = *(u8**)(D_004864D8[idx] + 4);
        CVector negDir;
        negDir.x = -dir[0];
        negDir.y = -dir[1];
        negDir.z = -dir[2];
        *(CVector*)(frame + 0x30) = negDir;
        FUN_001b4688(frame);
        D_004864D8[idx][2] = 1;
        D_004E5C10[idx] = strength;
        s32 next = D_004864E4 + 1;
        if (next >= 3) {
            next = 3;
        }
        D_004864E4 = next;
    }
}

void FUN_001a6ce0(void) {
    for (s32 i = 0; i < D_004864E4; i++) {
        D_004864D8[i][2] = 0;
    }
    D_004864E4 = 0;
}

void FUN_001a6d28(f32 mult) {
    D_004E5BE8.red = D_004E5BB8.red * mult;
    D_004E5BE8.green = D_004E5BB8.green * mult;
    D_004E5BE8.blue = D_004E5BB8.blue * mult;
    D_004E5BF8.red = D_004E5BD8.red * mult;
    D_004E5BF8.green = D_004E5BD8.green * mult;
    D_004E5BF8.blue = D_004E5BD8.blue * mult;
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BE8;
    *(RwRGBAReal*)(D_004864D4 + 0x18) = D_004E5BF8;
    __asm__ __volatile__("nop");
}

void FUN_001a6df0(void) {
    D_004E5BE8.red = 0.6f;
    D_004E5BE8.green = 0.6f;
    D_004E5BE8.blue = 0.6f;
    D_004E5BF8.red = D_004E5BD8.red + (1.0f - D_004E5BD8.red) * 0.4f;
    D_004E5BF8.green = D_004E5BD8.green + (1.0f - D_004E5BD8.green) * 0.4f;
    D_004E5BF8.blue = D_004E5BD8.blue + (1.0f - D_004E5BD8.blue) * 0.4f;
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BE8;
    *(RwRGBAReal*)(D_004864D4 + 0x18) = D_004E5BF8;
    __asm__ __volatile__("nop");
}

void FUN_001a6ed0(void) {
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BB8;
    FUN_001a6258(&D_004E5BB8.red);
    *(RwRGBAReal*)(D_004864D4 + 0x18) = D_004E5BD8;
}

void FUN_001a6f50(void) {
    D_004864D4[2] = 0;
}

void FUN_001a6f60(void) {
    D_004864D4[2] = 1;
}

void FUN_001a6f78(void) {
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004864E8;
    __asm__ __volatile__("nop");
}

void FUN_001a6fb0(void) {
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BB8;
    FUN_001a6258(&D_004E5BB8.red);
}

void FUN_001a7000(void) {
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BC8;
    __asm__ __volatile__("nop");
}

__asm__(".balign 8\n");
void FUN_001a7038(void) {
    u8* mgr = (u8*)FUN_00265880();
    u32 pipe = *(u32*)(mgr + 0x10);
    FUN_0040f530(pipe, 0, 0, 0);
    s32 i = 0;
    do {
        FUN_0040f4b8(pipe, i, 0, 0, 0);
        i++;
    } while (i != 4);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (ee-as delay-slot scheduling diff only)
void FUN_001a70b0(u8* light, void* unused) {
    (void)unused;
    if (light != NULL) {
        RwRGBAReal* col = (RwRGBAReal*)(light + 0x18);
        u32 b = (u32)FUN_0030c984(col->blue * 255.0f);
        u32 g = (u32)FUN_0030c984(col->green * 255.0f);
        u32 r = (u32)FUN_0030c984(*(f32*)(light + 0x18) * 255.0f);
        u8* mgr = (u8*)FUN_00265880();
        u32 pipe = *(u32*)(mgr + 0x10);
        r = (u32)FUN_0030c984((f32)r * 1.6f);
        g = (u32)FUN_0030c984((f32)g * 1.6f);
        b = (u32)FUN_0030c984((f32)b * 1.6f);
        if (r > 0xff) r = 0xff;
        if (g > 0xff) g = 0xff;
        if (b > 0xff) b = 0xff;
        FUN_0040f530(pipe, r & 0xff, g & 0xff, b & 0xff);
        FUN_0040f5a0(pipe, 0xff, 0xff, 0xff);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a70b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only on clamping)
void FUN_001a7260(u8* light, u8 idx, void* unused) {
    (void)unused;
    u8* frame = (u8*)FUN_001b50b0(*(void**)(light + 4));
    CVector* at = (CVector*)(frame + 0x20);
    RwRGBAReal* col = (RwRGBAReal*)(light + 0x18);
    u32 b = (u32)FUN_0030c984(col->blue * 255.0f);
    u32 g = (u32)FUN_0030c984(col->green * 255.0f);
    u32 r = (u32)FUN_0030c984(*(f32*)(light + 0x18) * 255.0f);
    if (b > 0xff) b = 0xff;
    if (r > 0xff) r = 0xff;
    if (g > 0xff) g = 0xff;
    CVector tmp;
    if (*(f32*)(D_00486838 + 0x3378) > 0.0f) {
        tmp.x = -D_00711730.x;
        tmp.y = -D_00711730.y;
        tmp.z = -D_00711730.z;
    } else {
        tmp.x = *(f32*)(frame + 0x20);
        tmp.y = at->y;
        tmp.z = at->z;
    }
    u8* mgr = (u8*)FUN_00265880();
    u32 pipe = *(u32*)(mgr + 0x10);
    f32 dir[4];
    dir[0] = at->x;
    dir[1] = at->y;
    dir[2] = at->z;
    dir[3] = 1.0f;
    FUN_0040f428(pipe, idx, dir);
    FUN_0040f4b8(pipe, idx, r & 0xff, g & 0xff, b & 0xff);
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a7260);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (slt/movn vs slti/movz clamp diff only)
void FUN_001a73e0(u8* atomic, void* param2) {
    u32 flags = *(u32*)(*(u8**)(atomic + 0x14) + 0x34);
    if ((flags & 2) != 0) {
        if ((D_004864D4[2] & 1) != 0) {
            FUN_001a70b0(D_004864D0, param2);
            FUN_001a7260(D_004864D4, 0, param2);
            for (s32 i = 0; i < D_004864E4; i++) {
                FUN_001a7260(D_004864D8[i], (u8)(i + 1), param2);
            }
        } else {
            FUN_001a70b0(D_004864D0, param2);
        }
    } else if ((flags & 8) != 0) {
        RwRGBAReal col = D_004A6EE0;
        *(RwRGBAReal*)(D_004864D0 + 0x18) = col;
        FUN_001a70b0(D_004864D0, param2);
        if (D_004864CC != 0) {
            u8* base = D_00486838;
            s32 rv = (s32)(*(f32*)(base + 0x3280) * 255.0f);
            s32 rc = (rv < 0) ? 0 : (rv > 0xff ? 0xff : rv);
            u8 r8 = (u8)rc;
            s32 gv = (s32)(*(f32*)(base + 0x3284) * 255.0f);
            s32 gc = (gv < 0) ? 0 : (gv > 0xff ? 0xff : gv);
            u8 g8 = (u8)gc;
            s32 bv = (s32)(*(f32*)(base + 0x3288) * 255.0f);
            s32 bc = (bv < 0) ? 0 : (bv > 0xff ? 0xff : bv);
            u8 b8 = (u8)bc;
            u8* mgr = (u8*)FUN_00265880();
            FUN_001cece8(*(u32*)(mgr + 8), r8, g8, b8, 1, 1);
        }
        s32 r2 = FUN_0030c984(D_004E5BB8.red * 255.0f);
        s32 g2 = FUN_0030c984(D_004E5BB8.green * 255.0f);
        s32 b2 = FUN_0030c984(D_004E5BB8.blue * 255.0f);
        u8* mgr = (u8*)FUN_00265880();
        FUN_001ced88(*(u32*)(mgr + 8), (u8)r2, (u8)g2, (u8)b2);
    } else {
        FUN_001a7038();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a73e0);
#endif

INCLUDE_ASM("asm/nonmatchings/world2", func_001A7650);

void FUN_001a7660(const char* src, u16* dst) {
    while (*src != '\0') {
        *dst++ = (u16)(u8)*src++;
    }
    *dst = 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register diff only: a2 copy of src)
u16* FUN_001a7690(u16* dst, u16* src) {
    u16* p = dst;
    while (*p != 0) {
        p++;
    }
    while (*src != 0) {
        *p++ = *src++;
    }
    *p = 0;
    return dst;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a7690);
#endif

u16* FUN_001a76f8(u16* dst, u16* src) {
    u16* p = dst;
    while (*src != 0) {
        *p++ = *src++;
    }
    *p = 0;
    return dst;
}

u16* FUN_001a7728(u16* dst, u16* src) {
    u16* p = dst;
    u16 c = *src;
    while (c != 0) {
        if (c >= 'a' && c <= 'z') {
            c = (u16)(c + 0xFFE0u);
            src++;
            *p = c;
        } else {
            *p = c;
            src++;
        }
        p++;
        c = *src;
    }
    *p = 0;
    return dst;
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
u16* func_001A7778(u16* text, u8* colour, s32* toggleA, s32* toggleB) {
    u16* p = text + 1;
    D_004E5C20.m_nActive = 0;
    if ((D_004E5C20.m_nColorBits & 0xFFFFFF) != 0) {
        switch (*p) {
        case 0x42:
            *toggleB ^= 1;
            break;
        case 0x59:
            colour[0] = 0xFF;
            colour[1] = 0xE3;
            colour[2] = 0x4F;
            break;
        case 0x62:
            colour[0] = 0x4D;
            colour[1] = 0x9B;
            colour[2] = 0xD2;
            break;
        case 0x66:
            *toggleA ^= 1;
            break;
        case 0x67:
            colour[0] = 0xFF;
            colour[1] = 0x96;
            colour[2] = 0xE1;
            break;
        case 0x68:
            colour[0] = 0xFF;
            colour[1] = 0xFF;
            colour[2] = 0xFF;
            break;
        case 0x6C:
            colour[0] = 0;
            colour[1] = 0;
            colour[2] = 0;
            break;
        case 0x6F:
            colour[0] = 0xE5;
            colour[1] = 0x7D;
            colour[2] = 0x7E;
            break;
        case 0x70:
            colour[0] = 0x97;
            colour[1] = 0x52;
            colour[2] = 0xC5;
            break;
        case 0x71:
            colour[0] = 0xC7;
            colour[1] = 0x90;
            colour[2] = 0xCB;
            break;
        case 0x72:
            colour[0] = 0xAE;
            colour[1] = 0x00;
            colour[2] = 0x00;
            break;
        case 0x74:
            colour[0] = 0x56;
            colour[1] = 0xD4;
            colour[2] = 0x92;
            break;
        case 0x77:
            colour[0] = 0xE1;
            colour[1] = 0xE1;
            colour[2] = 0xE1;
            break;
        case 0x78:
            colour[0] = 0x84;
            colour[1] = 0x92;
            colour[2] = 0xC5;
            break;
        case 0x79:
            colour[0] = 0xFF;
            colour[1] = 0xFF;
            colour[2] = 0x00;
            break;
        default:
            break;
        }
    }
    while (*p != 0x7E) {
        p++;
    }
    return p + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", func_001A7778);
#endif
#ifdef NON_MATCHING
u16* func_001A7930(u16* text) {
    u16* p = text + 1;
    D_004E5C20.m_nActive = 0;
    if ((D_004E5C20.m_nColorBits & 0xFFFFFF) != 0) {
        switch (*p) {
        case 0x42:
            D_004E5C20.m_nToggle20 = (D_004E5C20.m_nToggle20 == 0);
            break;
        case 0x62:
            D_004E5C20.m_nRed = 0x1B;
            D_004E5C20.m_nGreen = 0x59;
            D_004E5C20.m_nBlue = 0x82;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x66:
            D_004E5C20.m_nToggle1F = (D_004E5C20.m_nToggle1F == 0);
            if (!D_004E5C20.m_nToggle1F) {
                D_004E5C20.m_nFlag03 = 0xFF;
            }
            break;
        case 0x67:
            D_004E5C20.m_nRed = 0xFF;
            D_004E5C20.m_nGreen = 0x96;
            D_004E5C20.m_nBlue = 0xE1;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x68:
            D_004E5C20.m_nRed = 0xFF;
            D_004E5C20.m_nGreen = 0xFF;
            D_004E5C20.m_nBlue = 0xFF;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x6C:
            D_004E5C20.m_nRed = 0;
            D_004E5C20.m_nGreen = 0;
            D_004E5C20.m_nBlue = 0;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x6F:
            D_004E5C20.m_nRed = 0xE5;
            D_004E5C20.m_nGreen = 0x7D;
            D_004E5C20.m_nBlue = 0x7E;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x70:
            D_004E5C20.m_nRed = 0xA8;
            D_004E5C20.m_nGreen = 0x6E;
            D_004E5C20.m_nBlue = 0xFC;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x71:
            D_004E5C20.m_nRed = 0xC7;
            D_004E5C20.m_nGreen = 0x90;
            D_004E5C20.m_nBlue = 0xCB;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x72:
            D_004E5C20.m_nRed = 0xFF;
            D_004E5C20.m_nGreen = 0x48;
            D_004E5C20.m_nBlue = 0x4D;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x74:
            D_004E5C20.m_nRed = 0x56;
            D_004E5C20.m_nGreen = 0xD4;
            D_004E5C20.m_nBlue = 0x92;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x77:
            D_004E5C20.m_nRed = 0xE1;
            D_004E5C20.m_nGreen = 0xE1;
            D_004E5C20.m_nBlue = 0xE1;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x78:
            D_004E5C20.m_nRed = 0x84;
            D_004E5C20.m_nGreen = 0x92;
            D_004E5C20.m_nBlue = 0xC5;
            D_004E5C20.m_nActive = 1;
            break;
        case 0x79:
            D_004E5C20.m_nRed = 0xFF;
            D_004E5C20.m_nGreen = 0xE3;
            D_004E5C20.m_nBlue = 0x4F;
            D_004E5C20.m_nActive = 1;
            break;
        default:
            break;
        }
    }
    while (*p != 0x7E) {
        p++;
    }
    return p + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", func_001A7930);
#endif
INCLUDE_ASM("asm/nonmatchings/world2", func_001A7B28);
