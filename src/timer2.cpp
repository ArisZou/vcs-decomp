#include "common.h"
#include "timer2.h"
#include "misc_00408380.h"
#include "CMatrix.h"
#include "CStats.h"

extern "C" {
    extern u32 D_004882A0;
    extern s32 D_004882A4;
    extern s32 D_004882A8;
    extern s32 D_004882AC;
    extern s32 D_004882B0;
    extern u32 D_004882B4;
    extern s32 D_004882B8;
    extern f32 D_004882C0[];
    extern f32 D_004882C4;
    extern f32 D_004882C8[];
    extern f32 D_004882CC;
    extern s32 D_004882D0;
    extern u8* D_00488300[2];
    extern u32 GsRegQueueCount __asm__("D_00488308");
    extern s32 D_0048830C;
    extern Timer2CtrlBlock* D_00488310;
    extern s32 D_00488314;
    extern s32 D_00488318;
    extern u32 D_004882DC;
    extern u64 D_004882E0[];
    extern u64 D_004882E8;
    extern u64 D_004882F0[];
    extern u64 D_004882F8;
    extern s32 D_004882D4;
    extern Timer2VUState* D_004882D8;
    extern Timer2FlagPair D_004B4C08;
    extern Timer2FlagPair D_004B4CC8;
    extern Timer2GsRegTable D_004B4CD0;
    extern Timer2GsRegTable D_004B4CE0;
    extern f32 D_004CD570[4];
    extern s32 D_004CD578;
    extern s32 D_00488320;
    extern s32 D_00488324;
    extern s32 D_00488328;
    extern s32 D_0048832C;
    extern s32 D_0048A624;
    extern u8* D_004CD56C;
    extern s32 D_004CD57C;
    extern s32 D_004CD580;
    extern void* D_00742AB0[4];
    extern u8 D_00520860[];
    extern Timer2MatBlock D_00520A40;
    extern GsBuffer00520F90 GsBuffer __asm__("D_00520F90");
    extern Timer2GsRegPair D_00729510Regs[] __asm__("D_00729510");
    extern f32 D_00742AD0[4];
    extern f32 D_00742AC0[4];
    extern u64 D_00742B50[2];
    extern u8 VU1DataStart[] __asm__("D_004947B0");
    extern u8 D_004947F0[];
    extern u8 D_00494830[];
    extern u8 D_00494870[];
    extern u8 D_004949B0[];
    extern u8 D_00494A70[];
    extern u8 D_00494AC0[];
    extern u8 D_00494B60[];
    extern u8 D_00494BC0[];
    extern Timer2Pair32 D_00742B30[2];
    extern Timer2Pair32 D_00742B40[2];
    extern u8 D_002AC310[];
    extern u8 D_002AC380[];
    extern u8 D_002AC4D8[];
    extern u8 D_002AC548[];
    extern u8 D_002AC5A8[];
    extern u8 D_002AC820[];
    extern u8 D_002AC878[];
    extern u8 VU1MicrocodeStart[] __asm__("func_002AC130");
    extern Timer2CtrlBlock D_00742AE0;
    extern Timer2RegBlock D_00742B10;

    void* FUN_001aa998(void* dst, const void* src);
    void FUN_001aa9c0(void* out, const void* a, const void* b);
    void Timer2_PushNodePool(Timer2NodePool* pool, u32* link) __asm__("FUN_002f4ef8");
    void Timer2_Initialise(void) __asm__("FUN_002f4fa0");
    void Timer2_EmitCameraPacket(Timer2Pair32* textureBase0, Timer2Pair32* clutBase0,
                                 Timer2Pair32* textureBase1, Timer2Pair32* clutBase1) __asm__("FUN_002f53d8");
    void Timer2_EmitFlusha(void) __asm__("FUN_002f5520");
    void Timer2_SetInstanceMatrix(const void* matrix) __asm__("FUN_002f5560");
    void Timer2_SetProjection(f32 viewWindowX, f32 viewWindowY, f32 nearZ, f32 farZ) __asm__("FUN_002f57a0");
    void Timer2_SetRenderRect(const Timer2Vec4* rect, s32 c, f32 a, f32 b) __asm__("FUN_002f5a18");
    void FUN_002f5c38(f32 a, f32 b);
    void FUN_002f5c80(s32 v);
    void Timer2_SetShaderProgram(u8* program) __asm__("FUN_002f5cd8");
    void Timer2_SetRenderMode(s32 mode) __asm__("FUN_002f5d40");
    void Timer2_SetBlendFlag(s32 flag) __asm__("FUN_002f5d68");
    void Timer2_SetAlphaTestEnable(s32 enable) __asm__("FUN_002f5d90");
    void Timer2_SetStateFloat(f32 value) __asm__("FUN_002f5e00");
    void Timer2_SetStateMode(s32 enable) __asm__("FUN_002f5e30");
    void Timer2_SetBackgroundColor(u32 v) __asm__("FUN_002f5ea0");
    void Timer2_SetStateFlag2(s32 idx, s32 enable) __asm__("FUN_002f5f10");
    void Timer2_SetFogColor(u32 color) __asm__("FUN_002f5fb8");
    void Timer2_SetFogRange(f32 fogStart, f32 fogEnd) __asm__("FUN_002f6008");
    void Timer2_EmitScissor(s32 idx, const Timer2Vec4* rect) __asm__("FUN_002f6088");
    bool Timer2_IsStateClear(void) __asm__("FUN_002f6190");
    void Timer2_UpdateGifTag(s32 idx, u32 val) __asm__("FUN_002f61c0");
    void FUN_002f6268(s32 idx, u32 mask, s32 enable);
    void Timer2_SetTex0(s32 idx, u32 psm, u32 tbw, u32 tw, u32 th, s32 tcc, u32 tbp) __asm__("FUN_002f6968");
    void Timer2_UploadClut(s32 idx, u8* clutData, u32 psm, u32 entries, s32 flush) __asm__("FUN_002f6a78");
    u64 Timer2_GetTexRegister(s32 idx) __asm__("FUN_002f6dc8");
    void Timer2_SetTextureFunction(s32 idx, u32 val) __asm__("FUN_002f6de0");
    void Timer2_SetTextureMinFilter(s32 idx, u32 val) __asm__("FUN_002f6e68");
    void Timer2_SetTextureMagFilter(s32 idx, u32 val) __asm__("FUN_002f6ee0");
    void Timer2_SetTextureLod(s32 idx, u32 lodClamp, u32 lodBias, u32 lcm) __asm__("FUN_002f6f58");
    void Timer2_SetTextureMatrix(const Timer2TexMatrix* matrix) __asm__("FUN_002f7090");
    void Timer2_SetFrameBuffer(s32 idx, u32 fbp, u32 fbw, u32 fbh, u32 psm, u32 fbmsk) __asm__("FUN_002f71a0");
    void Timer2_ResetCounters(void) __asm__("FUN_002f7348");
    void Timer2_SetRenderFlagDirty(void) __asm__("FUN_002f7370");
    void Timer2_SetRenderState(u32 flags) __asm__("FUN_002f7388");
    void FUN_002f73c0(u32 mask);
    void Timer2_ResetCallbackState(void) __asm__("FUN_002f73d8");
    s32 FUN_002f7420(void);
    s32 Timer2_TestSphereVisibility(const void* shape, s32 flag) __asm__("FUN_002f7430");
    s32 Timer2_TestBoxVisibility(const void* box, s32 flag) __asm__("FUN_002f7528");
    void FUN_002f8028(void);
#ifdef NON_MATCHING
    void Timer2_ResetDmaCallState(void) __asm__("FUN_002f8048");
    void Timer2_SetPendingDmaCall(s32 dmaCall) __asm__("FUN_002f8070");
#else
    void FUN_002f8048(void);
    void FUN_002f8070(s32 v);
#endif
    void FUN_002f80a0(void* packet);
    void Timer2_SubmitWorldGeometry(void* packet, u32 qwc) __asm__("FUN_002f7eb0");
    void Timer2_ClipAndDrawLine(s32 context, s32 primType, Timer2Im3dVertex* v0, Timer2Im3dVertex* v1) __asm__("FUN_002f95e0");
    void Timer2_ClipLineAgainstPlane(Timer2ClipVertex* v0, Timer2ClipVertex* v1, const Timer2Vec4* plane, u32 mask) __asm__("FUN_002f97f0");
    void Timer2_EmitIm3dLine(s32 context, s32 primType, Timer2ClipVertex* v0, Timer2ClipVertex* v1) __asm__("FUN_002f9aa0");
    void Timer2_UpdateIm3dClipMatrix(void) __asm__("FUN_002f9388");
    void Timer2_UpdateViewportMatrices(void) __asm__("FUN_002f9d20");
    void Timer2_QueueEndMarker(void) __asm__("FUN_002f9ce8");
    void Vec4fToInt(void* color) __asm__("FUN_0032e4b4");
    void Vec4fFromInt(void* color) __asm__("FUN_0032e4d0");
    void Vec4f_FloatToFixed4(void* pos) __asm__("FUN_0032e4ec");
    u32 Vec4f_ClipFlags(void* clipVert) __asm__("FUN_0032e508");
    void Timer2_ProjectPointToScreen(f32 x, f32 y, f32 z, f32* outX, f32* outY, f32* outW, f32* outZ) __asm__("FUN_002f9e70");
    void Timer2_ProjectDepthToInt(f32 depth) __asm__("FUN_002f9f58");
    void Timer2_UploadRangeTransform(f32 x, f32 y, f32 z) __asm__("FUN_002f9fa0");
    void Timer2_SetTextureBase(s32 tbp) __asm__("FUN_002fa118");
    s32 Timer2_GetTextureBase(void) __asm__("FUN_002fa128");
    s32 Timer2_GetProgressTier(void) __asm__("FUN_002fa2c0");
    s32 FloatToInt(f32 v) __asm__("FUN_0030c984");
    u32 GsBuffer_GetFreeSpace(void* p) __asm__("FUN_00478628");

    extern s32 D_00520840;
    extern u8 D_00520690[];
    extern u8 D_00520D10[];
    extern u32 D_00520D50[4];
    void* FUN_002f4e70(void* p);
    f32 Timer2_Log2(f32 x) __asm__("FUN_002f7008");
    void Timer2_SetZBuffer(s32 idx, u32 zbp, u32 psm, s32 zmsk) __asm__("FUN_002f72c8");
    f32 FUN_0032e3d0(void* a, void* b);
    void Timer2_SetInstanceMatrixRef(const void* matrix) __asm__("FUN_002f55b0");
    void Timer2_SetCameraMatrix(const CMatrix* cameraMatrix, const CVectorPad* cameraPos) __asm__("FUN_002f5628");
    void Timer2_ResetMatrices(s32 reset, s32 tag) __asm__("FUN_002fa138");
    u8* Timer2_GetNodePool(void) __asm__("FUN_002f4ea8");
    void FUN_002f5608(void);
    void FUN_002fa2a0(void);

    void FUN_002f8710(void);
    void Timer2_FlushRenderState(void) __asm__("FUN_002f8710");
    void DestroyCallbackNode(void* a) __asm__("FUN_0022f6b8");
    void ResetCallbackNode(void* a) __asm__("FUN_0022f6e8");
    void FUN_001aaa38(void* out, void* mat, void* vec);
    void FUN_0039cda0(f32 scale, void* vec);
    void Vu0Upload3Matrices(u32, void*) __asm__("FUN_0030c900");
    void Vu0UploadMatrix(u32, void*) __asm__("FUN_0030c940");
    void FUN_0030c978(s32);
    void Vu0TestSphereVisibility(u32, const void*, s32*, s32*) __asm__("FUN_0030c8a8");
    void Vu0TestBoxVisibility(u32, const void*, s32*, s32*) __asm__("FUN_0030c8d4");
    void FUN_0032e440(void*);
    void FUN_00266608(void* pkt, u32 psm, u32 w, u32 h, u32 size, u8* data, u32 tbp);
    void BuildTextureUploadPacket(void* pkt, u32 psm, u32 w, u32 h, u32 size, u8* data, u32 tbp) __asm__("FUN_003298d8");
    void FUN_0047a850(s32, s32);
    void Timer2_UpdateMatrices(void) __asm__("FUN_002f7620");
    extern u8 func_002D21E0[];
    extern u8 D_002D21F0[];
    extern u8 D_002D22C8[];
    extern u8 D_002D22D8[];
    extern u8 D_002D2410[];
    extern u8 D_002D2478[];
    extern u8 D_002D2498[];
    extern u8 D_005208A0[];
    extern CMatrix D_005208E0;
    extern CMatrix D_00520920;
    extern CMatrix D_00520960;
    extern Timer2Vec4 D_005209A0[6];
    extern Timer2Vec4 D_00520990;
    extern u8 D_00520A00[];
    extern CMatrix D_00520A80;
    extern Timer2Vec4 D_00520AC0;
    extern CMatrix D_00520AD0[3];
    extern CMatrix D_00520B90[3];
    extern CMatrix D_00520C50[3];
    void IdentityU64(void* v) __asm__("FUN_002736e0");
    void PlaneFromPointNormal(void* out, void* n, void* p) __asm__("FUN_002736f0");
    void Vec4fAdd(void* out, void* a, void* b) __asm__("FUN_0032e388");
    void Vec4f_Scale(f32 scale, void* out, const void* in) __asm__("FUN_0032e530");
    void FUN_0039cd68(f32 x, f32 y, f32 z, void* out);
    void* IdentityPtr(void* self) __asm__("FUN_003f9e48");
    void FUN_003f9e50(void* mat);
    void FUN_003f9ea0(f32 x, f32 y, f32 z, f32 w, void* mat, s32 col);
    void FUN_003f9f48(void* mat, const void* pos);
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    u32 FUN_0017a080(void* buf);
    void FUN_0017a488(u32 obj, s32 flag);
    void* Starter_Init(void* buf, u32 obj) __asm__("FUN_00102d38");
    void Starter_Clear(void* obj) __asm__("FUN_00102d70");
    void Starter_AddProgram(void* obj, void* arg) __asm__("FUN_00102d80");
    void Starter_BuildPacket(void* obj) __asm__("FUN_00102de0");
    void* Renderer_CreateVuCodePacketSet(void* buf, void* a, void* b, void* c, void* d, void* e, void* f) __asm__("FUN_00371808");
    Timer2VUState* InitCallbackNode(void* buf, void* a, void* b, s32 c) __asm__("FUN_0022f660");
    void FUN_0039cd88(f32 x, f32 y, f32 z, f32 w, void* out);
    void InitTextureUploadCache(s32 a) __asm__("FUN_00329840");
    void InitOcclusionTables(void) __asm__("FUN_003fb408");
    extern u8 D_002AC800[];
    extern u8 D_002AD6E0[];
    extern u8 D_00368730[];
    extern u8 D_00368B60[];
    extern u8 D_00368F60[];
    extern u8 CGeneral_GetAngleBetweenPoints[];
    extern u8 func_00289360[];
    extern u8 D_00289740[];
    extern u8 D_00289AF0[];
    extern u8 CStats_Init[] __asm__("FUN_00289c20");
    extern u8 func_00178A28[];
    extern u8 D_00178CE0[];
    extern u8 D_00178FA0[];
    extern u8 CFileMgr_Initialise[] __asm__("FUN_001790d0");
    extern u8 D_002D2590[];
    void FUN_003f9fa0(f32 nearZ, f32 farZ, f32 offsetX, f32 offsetY, CMatrix* mat, const void* rect);
    void FUN_003fa060(f32 nearZ, f32 farZ, f32 viewWindowX, f32 viewWindowY, CMatrix* mat);
    s32 FUN_001cfae0(Timer2SlotLayout* out, s32 slotInfo, u32 mask, s32 flag);
    void Timer2_BindTexture(s32 idx, s32 psm, u32 logw, u32 logh, u32 mipCount, s32 tcc, u32 texa, u8* data, u32 flags) __asm__("FUN_002f62b8");
    void Timer2_SubmitIm3d(Timer2Im3dStreams* streams, u32 count, u32 mask) __asm__("FUN_002f8250");
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (dead-loop constructor prologue diff only)
void* FUN_002f4e70(void* p) {
    Timer2NodePool* pool = (Timer2NodePool*)p;
    pool->count = 0;
    pool->head = (u32*)pool;
    return pool;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f4e70);
#endif

#ifdef NON_MATCHING
u8* Timer2_GetNodePool(void) {
    if (D_00520840 == 0) {
        FUN_002f4e70(D_00520690);
        D_00520840 = 1;
    }
    return D_00520690;
}
#else
extern "C" u8* FUN_002f4ea8(void) {
    if (D_00520840 == 0) {
        FUN_002f4e70(D_00520690);
        D_00520840 = 1;
    }
    return D_00520690;
}
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4EF0);

#ifdef NON_MATCHING
void Timer2_PushNodePool(Timer2NodePool* pool, u32* link) {
    *link = reinterpret_cast<u32>(pool->head);
    pool->head = link;
}
#else
extern "C" void FUN_002f4ef8(u32 *node, u32 *link) {
    *link = node[0x1A0 / 4];
    node[0x1A0 / 4] = (u32)link;
}
__asm__("nop\nnop\n");
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4F10);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4F20);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4F30);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4F40);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4F50);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_Initialise(void) {
    D_004882DC = FUN_0017a080(AllocMemory(0x140));
    FUN_0017a488(D_004882DC, 0);

    D_004CD56C = static_cast<u8*>(Starter_Init(AllocMemory(0x60), D_004882DC));
    Starter_Clear(D_004CD56C);
    Starter_AddProgram(D_004CD56C, D_002AC800);
    Starter_AddProgram(D_004CD56C, D_002AD6E0);
    Starter_BuildPacket(D_004CD56C);

    D_00742AB0[0] = Renderer_CreateVuCodePacketSet(AllocMemory(0x10), D_00368730, D_00368B60, D_00368B60, D_00368F60, D_00368F60, CGeneral_GetAngleBetweenPoints);
    D_00742AB0[1] = Renderer_CreateVuCodePacketSet(AllocMemory(0x10), func_00289360, D_00289740, D_00289740, D_00289AF0, D_00289AF0, CStats_Init);
    D_00742AB0[3] = Renderer_CreateVuCodePacketSet(AllocMemory(0x10), func_00178A28 + 0x18, D_00178CE0, D_00178CE0, D_00178FA0, D_00178FA0, CFileMgr_Initialise);

    D_004882D8 = InitCallbackNode(AllocMemory(0x10), func_002D21E0, D_002D2590, 0x180);

    FUN_003f9e50(D_00520860);

    CVectorPad axis;
    FUN_0039cd88(1.0f, 0.0f, 0.0f, 0.0f, &axis);
    D_00520960.right = axis;
    FUN_0039cd88(0.0f, 1.0f, 0.0f, 0.0f, &axis);
    D_00520960.up = axis;
    FUN_0039cd88(0.0f, 0.0f, 1.0f, 0.0f, &axis);
    D_00520960.at = axis;
    FUN_0039cd88(0.0f, 0.0f, 0.0f, 0.0f, &axis);
    D_00520960.pos = axis;

    D_00742AC0[0] = 1.0f;
    D_00742AC0[1] = 1.0f;
    D_00742AC0[2] = 10.0f;
    D_00742AC0[3] = 1000.0f;

    D_00742AD0[0] = 0.0f;
    D_00742AD0[1] = 0.0f;
    D_00742AD0[2] = 640.0f;
    D_00742AD0[3] = 480.0f;

    D_004882C0[0] = 0.01f;
    D_004882C0[1] = 0.01f;
    D_004882C8[0] = 0.99f;
    D_004882C8[1] = 0.99f;

    D_004CD578 = 0x18;
    D_004CD570[2] = 2048.0f;
    D_004CD570[3] = 2048.0f;

    D_00742AE0.regs[0].f00 = 0x3000400000008000ULL;
    D_00742AE0.regs[1].f00 = 0x3000400000008000ULL;
    D_00742AE0.regs[0].f08 = 0x412;
    D_00742AE0.regs[0].f0c = 0;
    D_00742AE0.regs[1].f08 = 0x412;
    D_00742AE0.regs[1].f0c = 0;
    D_00742AE0.f34 = 0;

    Timer2_UpdateGifTag(0, 0xC);
    Timer2_UpdateGifTag(1, 0xC);
    Timer2_SetStateMode(1);
    Timer2_SetAlphaTestEnable(0);
    Timer2_SetStateFloat(1.0f);
    Timer2_SetStateFlag2(0, 0);
    Timer2_SetStateFlag2(1, 0);
    Timer2_SetBackgroundColor(0x80808080);

    D_00742AE0.f34 &= ~2;
    FUN_002f6268(0, 0x20, 0);
    FUN_002f6268(1, 0x20, 0);
    Timer2_SetShaderProgram(D_004CD56C);
    Timer2_SetRenderMode(1);
    Timer2_SetBlendFlag(0);

    D_00520D50[0] = 0x3E1DB380;
    D_00520D50[1] = 0xBF847A00;
    D_00520D50[2] = 0x4041BA98;
    D_00520D50[3] = 0xC00958B4;

    D_00488310 = &D_00742AE0;
    D_00742AE0.f40 = 0.0f;
    D_00742AE0.f44 = 0.0f;

    FUN_003f9e50(D_00520D10);
    InitTextureUploadCache(0x100);
    InitOcclusionTables();
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f4fa0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_EmitCameraPacket(Timer2Pair32* textureBase0, Timer2Pair32* clutBase0,
                             Timer2Pair32* textureBase1, Timer2Pair32* clutBase1) {
    u64* p = reinterpret_cast<u64*>(GsBuffer.unk18);
    *p++ = 0x10000000ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(p);
    p[0] = 0x1300000001000101ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(p + 1);
    p[1] = (static_cast<u64>(D_004882DC + 0x10) << 32) | 0x50000000ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(p + 2);
    p[2] = 0x1000000000000000ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(p + 3);
    D_004882A0 = 0x3E1F;
    Timer2_ResetCounters();
    Timer2_SetRenderFlagDirty();
    if (textureBase0 != NULL) {
        D_00742B30[0].f00 = textureBase0->f00;
        D_00742B30[0].f04 = textureBase0->f04;
    }
    if (clutBase0 != NULL) {
        D_00742B40[0].f00 = clutBase0->f00;
        D_00742B40[0].f04 = clutBase0->f04;
    }
    if (textureBase1 != NULL) {
        D_00742B30[1].f00 = textureBase1->f00;
        D_00742B30[1].f04 = textureBase1->f04;
    }
    if (clutBase1 != NULL) {
        D_00742B40[1].f00 = clutBase1->f00;
        D_00742B40[1].f04 = clutBase1->f04;
    }
    D_004882B8 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f53d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (64-bit constant synthesis diff only)
void Timer2_EmitFlusha(void) {
    u64* p = reinterpret_cast<u64*>(GsBuffer.unk18);
    *p = 0x10000000ULL;
    p++;
    GsBuffer.unk18 = reinterpret_cast<u32>(p);
    *p = 0x1300000001000101ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(p + 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5520);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (unused parameter move diff only)
void Timer2_SetInstanceMatrix(const void* matrix) {
    FUN_001aa998(D_00520860, matrix);
    D_004882B8 = 0;
    D_004882A0 |= 0x200;
    D_004882D4 |= 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5560);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void Timer2_SetInstanceMatrixRef(const void* matrix) {
    if (matrix != reinterpret_cast<const void*>(D_004882B8)) {
        D_004882B8 = reinterpret_cast<s32>(matrix);
        FUN_001aa998(D_00520860, matrix);
        D_004882A0 |= 0x200;
        D_004882D4 |= 4;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f55b0);
#endif

void FUN_002f5608(void) {
    Timer2_SetInstanceMatrixRef(D_00520D10);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_SetCameraMatrix(const CMatrix* cameraMatrix, const CVectorPad* cameraPos) {
    CMatrix orientation;
    CMatrix translation;
    CMatrix view;
    CVectorPad negPosition;
    CMatrix viewProduct;

    IdentityPtr(&orientation);
    IdentityPtr(&translation);
    IdentityPtr(&view);

    D_00520960.right = cameraMatrix->right;
    D_00520960.up = cameraMatrix->up;
    D_00520960.at = cameraMatrix->at;
    D_00520960.pos = *cameraPos;

    FUN_003f9e50(&orientation);
    FUN_003f9e50(&translation);
    Vec4f_Scale(-1.0f, &negPosition, cameraPos);
    FUN_003f9f48(&translation, &negPosition);
    FUN_003f9ea0(cameraMatrix->right.x, cameraMatrix->right.y, cameraMatrix->right.z, 0.0f, &orientation, 1);
    FUN_003f9ea0(cameraMatrix->up.x, cameraMatrix->up.y, cameraMatrix->up.z, 0.0f, &orientation, 2);
    FUN_003f9ea0(cameraMatrix->at.x, cameraMatrix->at.y, cameraMatrix->at.z, 0.0f, &orientation, 3);
    FUN_001aa9c0(&viewProduct, &orientation, &translation);
    FUN_001aa998(&view, &viewProduct);
    FUN_001aa998(D_005208A0, &view);
    D_004882A0 |= 0x400;
    D_004882D4 |= 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5628);
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F5798);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_SetProjection(f32 viewWindowX, f32 viewWindowY, f32 nearZ, f32 farZ) {
    Timer2Vec4 n;
    Timer2Vec4 p;

    D_00742AC0[0] = viewWindowX;
    D_00742AC0[1] = viewWindowY;
    D_00742AC0[2] = nearZ;
    D_00742AC0[3] = farZ;

    FUN_0039cd68(1.0f, 0.0f, -1.0f, &n);
    FUN_0039cd68(0.0f, 0.0f, 0.0f, &p);
    PlaneFromPointNormal(&D_005209A0[0], &n, &p);

    FUN_0039cd68(-1.0f, 0.0f, -1.0f, &n);
    FUN_0039cd68(0.0f, 0.0f, 0.0f, &p);
    PlaneFromPointNormal(&D_005209A0[1], &n, &p);

    FUN_0039cd68(0.0f, 1.0f, -1.0f, &n);
    FUN_0039cd68(0.0f, 0.0f, 0.0f, &p);
    PlaneFromPointNormal(&D_005209A0[2], &n, &p);

    FUN_0039cd68(0.0f, -1.0f, -1.0f, &n);
    FUN_0039cd68(0.0f, 0.0f, 0.0f, &p);
    PlaneFromPointNormal(&D_005209A0[3], &n, &p);

    FUN_0039cd68(0.0f, 0.0f, 1.0f, &n);
    FUN_0039cd68(0.0f, 0.0f, D_00742AC0[3], &p);
    PlaneFromPointNormal(&D_005209A0[4], &n, &p);

    FUN_0039cd68(0.0f, 0.0f, -1.0f, &n);
    FUN_0039cd68(0.0f, 0.0f, D_00742AC0[2], &p);
    PlaneFromPointNormal(&D_005209A0[5], &n, &p);

    FUN_003fa060(nearZ, farZ, viewWindowX, viewWindowY, &D_005208E0);
    D_004882A0 |= 0x800;
    D_004882D4 |= 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f57a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_SetRenderRect(const Timer2Vec4* rect, s32 c, f32 a, f32 b) {
    f32 subpixelScale = static_cast<f32>((1 << c) - 1);
    f32 offsetX = (-D_004882C0[D_004882D0] * subpixelScale + subpixelScale) * 0.0625f;
    f32 offsetY = (-D_004882C8[D_004882D0] * subpixelScale + subpixelScale) * 0.0625f;
    Timer2Vec4* savedRect = reinterpret_cast<Timer2Vec4*>(D_00742AD0);
    *savedRect = *rect;
    D_004CD578 = c;
    D_004CD570[0] = a;
    D_004CD570[1] = b;
    FUN_003f9fa0(offsetX, offsetY, a, b, &D_00520920, rect);
    f32 halfW = rect->z * 0.5f;
    f32 cx = a + rect->x + halfW;
    f32 halfH = rect->w * 0.5f;
    f32 cy = b + rect->y + halfH;
    D_00520AC0.x = halfW / ((cx < 2048.0f) ? cx : (4096.0f - cx));
    D_00520AC0.y = halfH / ((cy < 2048.0f) ? cy : (4096.0f - cy));
    D_00520AC0.z = 1.0f;
    D_00520AC0.w = 1.0f;
    Timer2_EmitScissor(0, rect);
    Timer2_EmitScissor(1, rect);
    D_004882A0 |= 0x1000;
    D_004882D4 |= 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5a18);
#endif

void FUN_002f5c38(f32 a, f32 b) {
    D_004882C4 = a;
    D_004882CC = b;
    Timer2_SetRenderRect(reinterpret_cast<Timer2Vec4*>(D_00742AD0), D_004CD578, D_004CD570[0], D_004CD570[1]);
}

void FUN_002f5c80(s32 v) {
    if (v != 0) {
        D_004882D0 = 1;
    } else {
        D_004882D0 = 0;
    }
    Timer2_SetRenderRect(reinterpret_cast<Timer2Vec4*>(D_00742AD0), D_004CD578, D_004CD570[0], D_004CD570[1]);
}
__asm__("nop\n");

#ifdef NON_MATCHING
void Timer2_SetShaderProgram(u8* program) {
    Timer2ShaderProgram* shader = reinterpret_cast<Timer2ShaderProgram*>(program);
    if (program != reinterpret_cast<u8*>(D_004882A8)) {
        D_004882A8 = reinterpret_cast<s32>(program);
        D_004882A0 |= 2;
    }
    if (shader->slotId != D_004882A4) {
        D_004882A0 |= 5;
        D_004882A4 = shader->slotId;
        if (D_004CD57C != 0) {
            D_004882A0 |= 0x2000;
        }
    }
}
#else
extern "C" void FUN_002f5cd8(u8* p) {
    if (p != (u8*)D_004882A8) {
        D_004882A8 = (s32)p;
        D_004882A0 |= 2;
    }
    if (*(s32*)(p + 0x50) != D_004882A4) {
        D_004882A0 |= 5;
        D_004882A4 = *(s32*)(p + 0x50);
        if (D_004CD57C != 0) {
            D_004882A0 |= 0x2000;
        }
    }
}
#endif

#ifdef NON_MATCHING
void Timer2_SetRenderMode(s32 mode) {
    if (mode != D_004882AC) {
        D_004882AC = mode;
        D_004882A0 |= 4;
    }
}
#else
extern "C" void FUN_002f5d40(s32 v) {
    if (v != D_004882AC) {
        D_004882AC = v;
        D_004882A0 |= 4;
    }
}
#endif

#ifdef NON_MATCHING
void Timer2_SetBlendFlag(s32 flag) {
    if (flag != D_004CD57C) {
        D_004CD57C = flag;
        D_004882A0 |= 0x2000;
    }
}
#else
extern "C" void FUN_002f5d68(s32 v) {
    if (v != D_004CD57C) {
        D_004CD57C = v;
        D_004882A0 |= 0x2000;
    }
}
#endif

#ifdef NON_MATCHING
void Timer2_SetAlphaTestEnable(s32 enable) {
    if (enable != 0) {
        if (!(D_00742AE0.f34 & 1)) {
            D_00742AE0.f34 |= 1;
            D_004882A0 |= 8;
        }
    } else {
        if (D_00742AE0.f34 & 1) {
            D_00742AE0.f34 &= ~1;
            D_004882A0 |= 8;
        }
    }
}
#else
extern "C" void FUN_002f5d90(s32 v) {
    if (v != 0) {
        if (!(D_00742AE0.f34 & 1)) {
            D_00742AE0.f34 |= 1;
            D_004882A0 |= 8;
        }
    } else {
        if (D_00742AE0.f34 & 1) {
            D_00742AE0.f34 &= ~1;
            D_004882A0 |= 8;
        }
    }
}
#endif

#ifdef NON_MATCHING
void Timer2_SetStateFloat(f32 value) {
    if (D_00742AE0.f3c != value) {
        D_004882A0 |= 8;
    }
    D_00742AE0.f3c = value;
}
#else
extern "C" void FUN_002f5e00(f32 v) {
    if (D_00742AE0.f3c != v)
        D_004882A0 |= 8;
    D_00742AE0.f3c = v;
}
#endif

#ifdef NON_MATCHING
void Timer2_SetStateMode(s32 enable) {
    if (static_cast<s32>(Timer2_IsStateClear()) != enable) {
        if (enable != 0) {
            D_00742B10.f00 = (reinterpret_cast<u32>(D_002AC878) - reinterpret_cast<u32>(VU1MicrocodeStart)) >> 3;
        } else {
            D_00742B10.f00 = (reinterpret_cast<u32>(D_002AC820) - reinterpret_cast<u32>(VU1MicrocodeStart)) >> 3;
        }
        D_004882A0 |= 8;
    }
}
#else
extern "C" void FUN_002f5e30(s32 v) {
    if ((s32)Timer2_IsStateClear() != v) {
        if (v != 0) {
            D_00742B10.f00 = ((u32)D_002AC878 - (u32)VU1MicrocodeStart) >> 3;
        } else {
            D_00742B10.f00 = ((u32)D_002AC820 - (u32)VU1MicrocodeStart) >> 3;
        }
        D_004882A0 |= 8;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
void Timer2_SetBackgroundColor(u32 v) {
    if (D_004882B4 != v) {
        D_00742AE0.f2c = v >> 24;
        D_004882B4 = v;
        D_004882A0 |= 8;
        D_00742AE0.f20 = v & 0xFF;
        D_00742AE0.f24 = (v >> 8) & 0xFF;
        D_00742AE0.f28 = (v >> 16) & 0xFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5ea0);
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F5F00);

#ifdef NON_MATCHING
void Timer2_SetStateFlag2(s32 idx, s32 enable) {
    if (D_00488314 != 0) {
        enable = 0;
    }
    if (enable != 0) {
        if (!(D_00742AE0.f34 & 2)) {
            D_00742AE0.f34 |= 2;
            D_004882A0 |= 8;
            FUN_002f6268(idx, 0x20, 1);
        }
    } else {
        if (D_00742AE0.f34 & 2) {
            D_00742AE0.f34 &= ~2;
            D_004882A0 |= 8;
            FUN_002f6268(idx, 0x20, 0);
        }
    }
}
#else
extern "C" void FUN_002f5f10(s32 a, s32 b) {
    if (D_00488314 != 0) {
        b = 0;
    }
    if (b != 0) {
        if (!(D_00742AE0.f34 & 2)) {
            D_00742AE0.f34 |= 2;
            D_004882A0 |= 8;
            FUN_002f6268(a, 0x20, 1);
        }
    } else {
        if (D_00742AE0.f34 & 2) {
            D_00742AE0.f34 &= ~2;
            D_004882A0 |= 8;
            FUN_002f6268(a, 0x20, 0);
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void Timer2_SetFogColor(u32 color) {
    u32 idx = GsRegQueueCount;
    u64 val = ((color & 0xFF) << 16) | (color & 0xFF00) | ((color >> 16) & 0xFF);
    D_00729510Regs[idx].reg = 0x3D;
    D_00729510Regs[idx].val = val;
    GsRegQueueCount = idx + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5fb8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
void Timer2_SetFogRange(f32 fogStart, f32 fogEnd) {
    f32 diff = fogEnd - fogStart;
    f32 f4c = -255.0f / diff;
    f32 f48 = (fogStart / diff + 1.0f) * 255.0f;
    if (f4c != D_00742AE0.f4c || f48 != D_00742AE0.f48) {
        D_00742AE0.f48 = f48;
        D_004882A0 |= 8;
        D_00742AE0.f4c = f4c;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6008);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_EmitScissor(s32 idx, const Timer2Vec4* rect) {
    u32 x0 = static_cast<u32>(FloatToInt(rect->x));
    u32 y0 = static_cast<u32>(FloatToInt(rect->y));
    u32 x1 = static_cast<u32>(FloatToInt((rect->x + rect->z) - 1.0f));
    u32 y1 = static_cast<u32>(FloatToInt((rect->y + rect->w) - 1.0f));
    u64 val = (static_cast<u64>(y1) << 48) | (static_cast<u64>(y0) << 32) |
              (static_cast<u64>(x1) << 16) | static_cast<u64>(x0);
    u32 i = GsRegQueueCount;
    D_00729510Regs[i].reg = (idx == 0) ? 0x40 : 0x41;
    D_00729510Regs[i].val = val;
    GsRegQueueCount = i + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6088);
#endif

#ifdef NON_MATCHING
bool Timer2_IsStateClear(void) {
    const u32 expected = (reinterpret_cast<u32 >(D_002AC878) - reinterpret_cast<u32 >(VU1MicrocodeStart)) >> 3;
    return (D_00742B10.f00 ^ expected) == 0;
}
#else
bool Timer2_IsStateClear(void) {
    return (D_00742B10.f00 ^ (((u32)D_002AC878 - (u32)VU1MicrocodeStart) >> 3)) == 0;
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void Timer2_UpdateGifTag(s32 idx, u32 val) {
    Timer2RegEntry& entry = D_00742AE0.regs[idx];
    const u64 oldTag = entry.f00;
    if (idx == 0) {
        val &= ~0x200U;
    } else {
        val |= 0x200U;
    }
    const u64 newTag = (oldTag & 0xFE00FFFFFFFF7FFFULL) | (static_cast<u64>(val) << 47);
    entry.f00 = newTag;
    if (oldTag != newTag) {
        D_004882A0 |= 8;
    }
    entry.f0c = (entry.f08 & 0xFFFC7FFF) | 0x28000;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f61c0);
#endif

void FUN_002f6268(s32 idx, u32 mask, s32 enable) {
    u32 val = (u32)(D_00742AE0.regs[idx].f00 >> 47);
    if (enable != 0) {
        val |= mask;
    } else {
        val &= ~mask;
    }
    Timer2_UpdateGifTag(idx, val);
}
__asm__("nop\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_BindTexture(s32 idx, s32 psm, u32 logw, u32 logh, u32 mipCount, s32 tcc, u32 texa, u8* data, u32 flags) {
    u64 key = (static_cast<u64>(static_cast<u32>(psm)) << 56) |
              (static_cast<u64>(mipCount & 0xFF) << 48) |
              (static_cast<u64>(logh & 0xFF) << 40) |
              (static_cast<u64>(logw & 0xFF) << 32) |
              static_cast<u64>(reinterpret_cast<u32>(data));
    if (tcc != 0) {
        key |= 0x80000000ULL;
    }
    if (key == D_00742B50[idx]) {
        return;
    }
    D_00742B50[idx] = key;
    if (data == NULL) {
        return;
    }

    u32 bpp = 0;
    switch (psm) {
    case 0:
        bpp = 0x20;
        break;
    case 1:
        bpp = 0x18;
        break;
    case 2:
    case 10:
        bpp = 0x10;
        break;
    case 0x13:
    case 0x1B:
        bpp = 8;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        bpp = 4;
        break;
    }

    u64* pkt0 = NULL;
    u64* pkt1 = NULL;
    if (D_00488318 == 0) {
        const u32 size = mipCount << 7;
        u64* cur = GsBuffer.GetPacketCursor();
        if (GsBuffer_GetFreeSpace(&GsBuffer) >= size) {
            GsBuffer.AdvancePacketCursor(size);
            pkt0 = cur;
        }
    } else {
        const u32 size = mipCount << 5;
        u64* cur = GsBuffer.GetPacketCursor();
        if (GsBuffer_GetFreeSpace(&GsBuffer) >= size) {
            GsBuffer.AdvancePacketCursor(size);
            pkt1 = cur;
        }
    }

    u32 mipTbp[8];
    u32 mipTbw[8];
    u32 tbp = D_00742B30[idx].f00;
    u32 curW = logw;
    u32 curH = logh;
    u8* mipData = data;
    for (u32 i = 0; i < mipCount; i++) {
        mipTbp[i] = tbp;
        const u32 bits = bpp << ((curW + curH) & 0x1F);
        const u32 bytes = bits >> 3;
        s32 uploadPsm = psm;
        u32 uploadW = curW;
        u32 uploadH = curH;
        const u32 nextW = curW - 1;
        const u32 nextH = curH - 1;
        if ((flags & 1) != 0) {
            if (psm == 0x13) {
                uploadPsm = 0;
                uploadW = nextW;
                uploadH = nextH;
            }
            if (psm == 0x14) {
                uploadPsm = 2;
                uploadW--;
                uploadH--;
            }
        }
        flags >>= 1;
        if (D_00488318 == 0) {
            FUN_00266608(pkt0, uploadPsm, uploadW, uploadH, bytes, mipData, tbp);
        } else {
            BuildTextureUploadPacket(pkt1, uploadPsm, uploadW, uploadH, bytes, mipData, tbp);
        }
        mipTbw[i] = (curW < 6) ? 0 : (curW - 6);
        tbp = (tbp + (bytes >> 2) + 0x3F) & ~0x3FU;
        mipData += bytes;
        if (curW != 0) {
            curW = nextW;
        }
        if (curH != 0) {
            curH = nextH;
        }
        pkt1 += 4;
        pkt0 += 0x10;
    }

    u64* p = GsBuffer.GetPacketCursor();
    *p++ = 0x10000005ULL;
    *p++ = 0x5100000500000000ULL;
    GsBuffer.SetPacketCursor(p);
    u64* pkt2 = NULL;
    if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x50) {
        GsBuffer.AdvancePacketCursor(0x50);
        pkt2 = p;
    }

    pkt2[0] = 0x1000000000008004ULL;
    pkt2[1] = 0xEULL;
    pkt2[2] = static_cast<u64>(texa & 0xFF) << 32;
    pkt2[3] = 0x3BULL;
    pkt2[4] = (static_cast<u64>(1U << mipTbw[3]) << 54) |
              (static_cast<u64>(mipTbp[3] >> 6) << 40) |
              (static_cast<u64>(1U << mipTbw[2]) << 34) |
              (static_cast<u64>(mipTbp[2] >> 6) << 20) |
              (static_cast<u64>(1U << mipTbw[1]) << 14) |
              static_cast<u64>(mipTbp[1] >> 6);
    pkt2[5] = static_cast<u64>(static_cast<u32>(idx + 0x34));
    pkt2[6] = (static_cast<u64>(1U << mipTbw[6]) << 54) |
              (static_cast<u64>(mipTbp[6] >> 6) << 40) |
              (static_cast<u64>(1U << mipTbw[6]) << 34) |
              (static_cast<u64>(mipTbp[5] >> 6) << 20) |
              (static_cast<u64>(1U << mipTbw[4]) << 14) |
              static_cast<u64>(mipTbp[4] >> 6);
    pkt2[7] = static_cast<u64>(static_cast<u32>(idx + 0x36));
    pkt2[8] = 0x42ULL;
    pkt2[9] = 0x3FULL;

    u64 tex0 = (static_cast<u64>(logh) << 30) |
               (static_cast<u64>(logw) << 26) |
               (static_cast<u64>(static_cast<u32>(psm)) << 20) |
               (static_cast<u64>(1U << mipTbw[0]) << 14) |
               static_cast<u64>(D_00742B30[idx].f00 >> 6);
    if (tcc != 0) {
        tex0 |= 0x400000000ULL;
    }
    Timer2FlagPair dirtyFlags = D_004B4C08;
    D_004882E0[idx] = (D_004882E0[idx] & 0xFFFFFFF800000000ULL) | tex0;
    D_004882A0 |= dirtyFlags.f[idx];
    FUN_0047a850(idx, mipCount);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f62b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_SetTex0(s32 idx, u32 psm, u32 tbw, u32 tw, u32 th, s32 tcc, u32 tbp) {
    D_00742B50[idx] = 0;
    u64 tex0 = (static_cast<u64>(th) << 30) |
               (static_cast<u64>(tw) << 26) |
               (static_cast<u64>(psm) << 20) |
               (static_cast<u64>(tbw) << 14) |
               static_cast<u64>(tbp >> 6);
    if (tcc != 0) {
        tex0 |= 0x400000000ULL;
    }
    Timer2FlagPair flags = D_004B4C08;
    D_004882E0[idx] = (D_004882E0[idx] & 0xFFFFFFF800000000ULL) | tex0;
    FUN_0047a850(idx, 1);
    D_004882A0 |= flags.f[idx];
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6968);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_UploadClut(s32 idx, u8* clutData, u32 psm, u32 entries, s32 flush) {
    Timer2FlagPair flags = D_004B4C08;
    if (clutData == D_00488300[idx]) {
        return;
    }
    D_00488300[idx] = clutData;
    if (clutData == NULL) {
        return;
    }
    u64* pkt0 = NULL;
    u64* pkt1 = NULL;
    if (D_00488318 == 0) {
        u64* cur = GsBuffer.GetPacketCursor();
        if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x80) {
            GsBuffer.AdvancePacketCursor(0x80);
            pkt0 = cur;
        }
    } else {
        u64* cur = GsBuffer.GetPacketCursor();
        if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x20) {
            GsBuffer.AdvancePacketCursor(0x20);
            pkt1 = cur;
        }
    }

    u32 bpp = 0;
    if (psm == 2 || psm == 10) {
        bpp = 0x10;
    } else if (psm == 0) {
        bpp = 0x20;
    }

    if (D_00488318 == 0) {
        if (entries == 0x100) {
            FUN_00266608(pkt0, psm, 4, 4, bpp << 5, clutData, D_00742B40[idx].f00);
        } else {
            FUN_00266608(pkt0, psm, 3, 1, bpp << 1, clutData, D_00742B40[idx].f00);
        }
    } else {
        if (entries == 0x100) {
            BuildTextureUploadPacket(pkt1, psm, 4, 4, bpp << 5, clutData, D_00742B40[idx].f00);
        } else {
            BuildTextureUploadPacket(pkt1, psm, 3, 1, bpp << 1, clutData, D_00742B40[idx].f00);
        }
    }

    if (flush != 0) {
        u64* p = GsBuffer.GetPacketCursor();
        *p++ = 0x10000002ULL;
        *p++ = 0x5100000200000000ULL;
        GsBuffer.SetPacketCursor(p);

        u64* pkt2 = NULL;
        if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x20) {
            GsBuffer.AdvancePacketCursor(0x20);
            pkt2 = p;
        }
        pkt2[0] = 0x1000000000008001ULL;
        pkt2[1] = 0xEULL;
        pkt2[2] = 0x42ULL;
        pkt2[3] = 0x3FULL;
    }

    D_004882E0[idx] = (D_004882E0[idx] & 0x1FFFFFFFFFULL) |
                      (static_cast<u64>(D_00742B40[idx].f00 >> 6) << 37) |
                      (static_cast<u64>(psm) << 51) |
                      0x2000000000000000ULL;
    D_004882A0 |= flags.f[idx];
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6a78);
#endif

#ifdef NON_MATCHING
u64 Timer2_GetTexRegister(s32 idx) {
    return D_004882E0[idx];
}
#else
u64 Timer2_GetTexRegister(s32 idx) {
    return D_004882E0[idx];
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (64-bit mask synthesis diff only)
void Timer2_SetTextureFunction(s32 idx, u32 val) {
    Timer2FlagPair flags = D_004B4C08;
    const u64 oldValue = D_004882E0[idx];
    const u64 shifted = static_cast<u64>(val) << 35;
    const u64 fieldMask = 0x1800000000ULL;
    if ((oldValue & fieldMask) != shifted) {
        D_004882E0[idx] = (oldValue & ~fieldMask) | shifted;
        D_004882A0 |= flags.f[idx];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6de0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
void Timer2_SetTextureMinFilter(s32 idx, u32 val) {
    const u64 oldValue = D_004882F0[idx];
    const u32 shifted = val << 6;
    Timer2FlagPair flags = D_004B4CC8;
    const u64 fieldMask = 0x1C0ULL;
    if (static_cast<u32>(oldValue & fieldMask) != shifted) {
        D_004882F0[idx] = (oldValue & ~fieldMask) | static_cast<u64>(shifted);
        D_004882A0 |= flags.f[idx];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6e68);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
void Timer2_SetTextureMagFilter(s32 idx, u32 val) {
    const u64 oldValue = D_004882F0[idx];
    const u32 magFilter = val << 5;
    Timer2FlagPair flags = D_004B4CC8;
    if (static_cast<u32>(oldValue & 0x20) != magFilter) {
        D_004882F0[idx] = (oldValue & ~0x20ULL) | magFilter;
        D_004882A0 |= flags.f[idx];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6ee0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_SetTextureLod(s32 idx, u32 lodClamp, u32 lodBias, u32 lcm) {
    const u64 oldValue = D_004882F0[idx];
    const u64 newFields = (static_cast<u64>(lodBias) << 32) |
                          (static_cast<u64>(lodClamp) << 19) |
                          static_cast<u64>(lcm);
    const u64 fieldMask = 0x00000FFF00180001ULL;
    Timer2FlagPair flags = D_004B4CC8;
    if ((oldValue & fieldMask) != newFields) {
        D_004882A0 |= flags.f[idx];
        D_004882F0[idx] = (oldValue & ~fieldMask) | newFields;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6f58);
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F7000);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
f32 Timer2_Log2(f32 x) {
    union {
        f32 f;
        s32 i;
        u32 u;
    } bits;
    bits.f = x;

    union {
        f32 f;
        u32 u;
    } mantissa;
    mantissa.u = (bits.u & 0xC07FFFFF) | 0x3F800000;
    const f32 m = mantissa.f;
    const s32 exponent = ((bits.i >> 23) & 0x7F) - 0x7F;

    f32 poly[4];
    poly[0] = m * m * m;
    poly[1] = m * m;
    poly[2] = m;
    poly[3] = 1.0f;

    return static_cast<f32>(exponent) + FUN_0032e3d0(poly, D_00520D50);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7008);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_SetTextureMatrix(const Timer2TexMatrix* matrix) {
    u64* p = reinterpret_cast<u64*>(GsBuffer.unk18);
    *p++ = 0x10000003ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(p);

    const u32 vuAddr = (reinterpret_cast<u32>(D_00494A70) - reinterpret_cast<u32>(VU1DataStart)) >> 4;
    *p++ = (static_cast<u64>(0x6C030000U | vuAddr) << 32) | 0x10000000ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(p);

    Timer2TexMatrix* dst = NULL;
    if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x30) {
        GsBuffer.AdvancePacketCursor(0x30);
        dst = reinterpret_cast<Timer2TexMatrix*>(p);
    }

    *dst = *matrix;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7090);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_SetFrameBuffer(s32 idx, u32 fbp, u32 fbw, u32 fbh, u32 psm, u32 fbmsk) {
    Timer2GsRegTable regs = D_004B4CD0;
    Timer2Vec4 rect;
    rect.x = 0.0f;
    rect.y = 0.0f;
    rect.z = static_cast<f32>(fbw);
    rect.w = static_cast<f32>(fbh);
    u32 i = GsRegQueueCount;
    D_00729510Regs[i].reg = regs.reg[idx];
    D_00729510Regs[i].val = (static_cast<u64>(fbmsk) << 32) |
                        (static_cast<u64>(psm) << 24) |
                        (static_cast<u64>(fbw >> 6) << 16) |
                        static_cast<u64>(fbp >> 11);
    GsRegQueueCount = i + 1;
    Timer2_EmitScissor(idx, &rect);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f71a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_SetZBuffer(s32 idx, u32 zbp, u32 psm, s32 zmsk) {
    Timer2GsRegTable regs = D_004B4CE0;
    u32 i = GsRegQueueCount;
    D_00729510Regs[i].reg = regs.reg[idx];
    D_00729510Regs[i].val = (static_cast<u64>(static_cast<u32>(zmsk)) << 32) |
                        (static_cast<u64>(psm & 0xF) << 24) |
                        static_cast<u64>(zbp >> 11);
    GsRegQueueCount = i + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f72c8);
#endif

#ifdef NON_MATCHING
void Timer2_ResetCounters(void) {
    D_00742B50[0] = 0;
    D_00742B50[1] = 0;
    D_00488300[0] = 0;
    D_00488300[1] = 0;
}
#else
void Timer2_ResetCounters(void) {
    D_00742B50[0] = 0;
    D_00742B50[1] = 0;
    D_00488300[0] = 0;
    D_00488300[1] = 0;
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
void Timer2_SetRenderFlagDirty(void) {
    D_004882A0 |= 0x10;
}

void Timer2_SetRenderState(u32 flags) {
    FUN_002f73c0(flags);
    Timer2_FlushRenderState();
    D_004882A0 = flags;
}
#else
extern "C" {
void FUN_002f7370(void);
void FUN_002f7388(u32 v);
}
void FUN_002f7370(void) {
    D_004882A0 |= 0x10;
}
__asm__("nop\n");

void FUN_002f7388(u32 v) {
    FUN_002f73c0(v);
    FUN_002f8710();
    D_004882A0 = v;
}
__asm__("nop\n");
#endif

void FUN_002f73c0(u32 mask) {
    D_004882A0 &= ~mask;
}

#ifdef NON_MATCHING
void Timer2_ResetCallbackState(void) {
    DestroyCallbackNode(D_004882D8);
    ResetCallbackNode(D_004882D8);
    D_004882D4 = 7;
}
#else
extern "C" void FUN_002f73d8(void);
void FUN_002f73d8(void) {
    DestroyCallbackNode(D_004882D8);
    ResetCallbackNode(D_004882D8);
    D_004882D4 = 7;
}
__asm__("nop\n");
#endif

#ifdef NON_MATCHING
void Timer2_Nop(void) __asm__("FUN_002f7418");
void Timer2_Nop(void) {
}

s32 Timer2_GetLastVisibility(void) __asm__("FUN_002f7420");
s32 Timer2_GetLastVisibility(void) {
    return D_004CD580;
}
#else
extern "C" {
void FUN_002f7418(void) {
}
}

s32 FUN_002f7420(void) {
    return D_004CD580;
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 Timer2_TestSphereVisibility(const void* shape, s32 flag) {
    s32 out0;
    s32 out1;
    FUN_0030c978(0xDC);
    if (D_004882D4 != 0) {
        Timer2_UpdateMatrices();
    }
    u32 target = (flag == 0) ? (u32)func_002D21E0 : (u32)D_002D21F0;
    u32 offset = ((target - D_004882D8->f0c) >> 3) + D_004882D8->f08;
    Vu0TestSphereVisibility(offset, shape, &out0, &out1);
    out1 &= 0xFFF;
    out0 &= 0xFFF;
    if ((out1 & 0x3F) != 0x3F) {
        if ((out0 & 0x3F) != 0) {
            D_004CD580 = 0;
            return 0;
        }
        if ((out1 & 0xFC0) != 0xFC0) {
            D_004CD580 = 2;
            return 2;
        }
    }
    D_004CD580 = 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7430);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 Timer2_TestBoxVisibility(const void* box, s32 flag) {
    s32 out0;
    s32 out1;
    FUN_0030c978(0xDC);
    if (D_004882D4 != 0) {
        Timer2_UpdateMatrices();
    }
    u32 target = (flag == 0) ? (u32)D_002D22C8 : (u32)D_002D22D8;
    u32 offset = ((target - D_004882D8->f0c) >> 3) + D_004882D8->f08;
    Vu0TestBoxVisibility(offset, box, &out0, &out1);
    out1 &= 0xFFF;
    out0 &= 0xFFF;
    if ((out1 & 0x3F) != 0x3F) {
        if ((out0 & 0x3F) != 0x3F) {
            D_004CD580 = 0;
            return 0;
        }
        if ((out1 & 0xFC0) != 0xFC0) {
            D_004CD580 = 2;
            return 2;
        }
    }
    D_004CD580 = 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7528);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_UpdateMatrices(void) {
    if (D_004882D4 & 1) {
        Timer2Vec4 vec;
        f32 viewX = D_00742AC0[0];
        f32 aspect = viewX / D_00742AC0[1];
        f32 guardX = viewX / D_00520AC0.x;
        f32 guardY = aspect / D_00520AC0.y;

        vec.x = 1.0f;
        vec.y = -viewX;
        vec.z = 0.0f;
        vec.w = 0.0f;
        FUN_0032e440(&vec);
        D_00520AD0[2].right.z = -vec.x;
        D_00520AD0[2].right.pad = vec.x;
        D_00520AD0[2].up.z = 0.0f;
        D_00520AD0[2].up.pad = 0.0f;
        D_00520AD0[2].at.z = vec.y;
        D_00520AD0[2].at.pad = vec.y;
        D_00520AD0[2].pos.z = 0.0f;
        D_00520AD0[2].pos.pad = 0.0f;

        vec.x = 1.0f;
        vec.y = -aspect;
        FUN_0032e440(&vec);
        D_00520AD0[2].right.x = 0.0f;
        D_00520AD0[2].right.y = 0.0f;
        D_00520AD0[2].up.x = -vec.x;
        D_00520AD0[2].up.y = vec.x;
        D_00520AD0[2].at.x = vec.y;
        D_00520AD0[2].at.y = vec.y;
        D_00520AD0[2].pos.x = 0.0f;
        D_00520AD0[2].pos.y = 0.0f;

        D_00520AD0[1].right.z = 0.0f;
        D_00520AD0[1].right.pad = 0.0f;
        D_00520AD0[1].up.z = 0.0f;
        D_00520AD0[1].up.pad = 0.0f;
        D_00520AD0[1].at.z = -1.0f;
        D_00520AD0[1].at.pad = 1.0f;
        D_00520AD0[1].pos.z = D_00742AC0[2];
        D_00520AD0[1].pos.pad = -D_00742AC0[3];

        vec.x = 1.0f;
        vec.y = -guardX;
        FUN_0032e440(&vec);
        D_00520AD0[1].right.x = -vec.x;
        D_00520AD0[1].right.y = vec.x;
        D_00520AD0[1].up.x = 0.0f;
        D_00520AD0[1].up.y = 0.0f;
        D_00520AD0[1].at.x = vec.y;
        D_00520AD0[1].at.y = vec.y;
        D_00520AD0[1].pos.x = 0.0f;
        D_00520AD0[1].pos.y = 0.0f;

        vec.x = 1.0f;
        vec.y = -guardY;
        FUN_0032e440(&vec);
        D_00520AD0[0].right.x = 0.0f;
        D_00520AD0[0].right.y = 0.0f;
        D_00520AD0[0].right.z = 0.0f;
        D_00520AD0[0].right.pad = 0.0f;
        D_00520AD0[0].up.x = 0.0f;
        D_00520AD0[0].up.y = 0.0f;
        D_00520AD0[0].up.z = -vec.x;
        D_00520AD0[0].up.pad = vec.x;
        D_00520AD0[0].at.x = -1.0f;
        D_00520AD0[0].at.y = 1.0f;
        D_00520AD0[0].at.z = vec.y;
        D_00520AD0[0].at.pad = vec.y;
        D_00520AD0[0].pos.x = D_00742AC0[2];
        D_00520AD0[0].pos.y = -D_00742AC0[3];
        D_00520AD0[0].pos.z = 0.0f;
        D_00520AD0[0].pos.pad = 0.0f;

        u32 offset = (((u32)D_002D2410 - D_004882D8->f0c) >> 3) + D_004882D8->f08;
        Vu0Upload3Matrices(offset, D_00520AD0);
        D_004882D4 |= 6;
    }
    if (D_004882D4 & 2) {
        u32 offset = (((u32)D_002D2478 - D_004882D8->f0c) >> 3) + D_004882D8->f08;
        Vu0UploadMatrix(offset, D_005208A0);
        D_004882D4 |= 4;
    }
    if (D_004882D4 & 4) {
        u32 offset = (((u32)D_002D2498 - D_004882D8->f0c) >> 3) + D_004882D8->f08;
        Vu0UploadMatrix(offset, D_00520860);
    }
    D_004882D4 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7620);
#endif

#ifdef NON_MATCHING
static inline void FlushGsRegQueue(void) {
    if (GsRegQueueCount != 0) {
        s32 count = GsRegQueueCount;
        s32 qwords = count + 2;
        u64* cur = (u64*)GsBuffer.unk18;
        u32 avail = GsBuffer_GetFreeSpace(&GsBuffer);
        u64* pkt = NULL;
        if (avail >= (u32)(qwords * 16)) {
            GsBuffer.unk18 += qwords * 16;
            pkt = cur;
        }
        ((u32*)pkt)[2] = 0x10000000;
        ((u32*)pkt)[3] = (u32)(count + 1) | 0x51000000;
        pkt[0] = (u64)(u32)((count + 1) | 0x10000000);
        pkt[3] = 0xE;
        pkt[2] = (u64)(u32)GsRegQueueCount | 0x1000000000008000ULL;
        for (u32 i = 0; i < (u32)GsRegQueueCount; i++) {
            pkt[4 + i * 2] = D_00729510Regs[i].val;
            pkt[5 + i * 2] = D_00729510Regs[i].reg;
        }
        GsRegQueueCount = 0;
    }
}

static inline void FlushTexGsRegs(void) {
    if ((D_004882A0 & 0x80) != 0) {
        u64 val = D_004882E0[0];
        u32 idx = GsRegQueueCount;
        D_00729510Regs[idx].reg = 6;
        D_00729510Regs[idx].val = val;
        GsRegQueueCount = idx + 1;
    }
    if ((D_004882A0 & 0x100) != 0) {
        u64 val = D_004882E0[1];
        u32 idx = GsRegQueueCount;
        D_00729510Regs[idx].reg = 7;
        D_00729510Regs[idx].val = val;
        GsRegQueueCount = idx + 1;
    }
    if ((D_004882A0 & 0x20) != 0) {
        u64 val = D_004882F0[0];
        u32 idx = GsRegQueueCount;
        D_00729510Regs[idx].reg = 0x14;
        D_00729510Regs[idx].val = val;
        GsRegQueueCount = idx + 1;
    }
    if ((D_004882A0 & 0x40) != 0) {
        u64 val = D_004882F0[1];
        u32 idx = GsRegQueueCount;
        D_00729510Regs[idx].reg = 0x15;
        D_00729510Regs[idx].val = val;
        GsRegQueueCount = idx + 1;
    }
    D_004882A0 &= ~0x1E0;
    FlushGsRegQueue();
}

// Logic-verified against SLUS_215.90
extern "C" void FUN_002f7908(void) {
    FlushTexGsRegs();
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7908);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002f7b30(void) {
    FlushTexGsRegs();
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7b30);
#endif

#ifdef NON_MATCHING
static inline void FlushGsRegs(void) {
    FUN_002f8710();
    FlushGsRegQueue();
}

static inline void EmitDmaCall(u32 addr) {
    u64* p = (u64*)GsBuffer.unk18;
    *p++ = ((u64)addr << 32) | 0x50000000ULL;
    GsBuffer.unk18 = (u32)p;
    *p++ = 0;
    GsBuffer.unk18 = (u32)p;
}

// Logic-verified against SLUS_215.90
void FUN_002f7d58(void* packet) {
    FlushGsRegs();
    EmitDmaCall((u32)packet);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7d58);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_SubmitWorldGeometry(void* packet, u32 qwc) {
    FlushGsRegs();
    u64* p = GsBuffer.GetPacketCursor();
    *p++ = (static_cast<u64>(reinterpret_cast<u32>(packet)) << 32) |
           0x30000000ULL | static_cast<u64>(qwc & 0x0FFFFFFF);
    GsBuffer.SetPacketCursor(p);
    *p++ = 0;
    GsBuffer.SetPacketCursor(p);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7eb0);
#endif

#ifdef NON_MATCHING
void Timer2_EnableFlag(void) __asm__("FUN_002f8028");
void Timer2_EnableFlag(void) {
    D_004882B0 = 1;
    D_004882A0 |= 4;
}
#else
void FUN_002f8028(void) {
    D_004882B0 = 1;
    D_004882A0 |= 4;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_ResetDmaCallState(void) {
    D_004882B0 = 0;
    D_0048830C = 0;
    D_004882A0 |= 4;
}

void Timer2_SetPendingDmaCall(s32 dmaCall) {
    if (D_0048830C != dmaCall) {
        D_004882A0 |= 0x80000000;
        D_0048830C = dmaCall;
    }
}
#else
void FUN_002f8048(void) {
    D_004882B0 = 0;
    D_0048830C = 0;
    D_004882A0 |= 4;
}
__asm__("nop\n");

void FUN_002f8070(s32 v) {
    if (D_0048830C != v) {
        D_004882A0 |= 0x80000000;
        D_0048830C = v;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002f80a0(void* packet) {
    FlushGsRegs();
    if ((s32)D_004882A0 < 0) {
        EmitDmaCall((u32)D_0048830C);
        D_004882A0 &= 0x7FFFFFFF;
    }
    EmitDmaCall((u32)packet);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f80a0);
#endif

#ifdef NON_MATCHING
static inline void EmitIm3dAttr(u64*& pkt, u32 baseAddr, u32 vertexOffset, u32 batchVerts, u32 slotOffset, u32 vifOp) {
    const u32 addr = baseAddr + vertexOffset * 0x10;
    pkt[0] = (static_cast<u64>(addr) << 32) | 0x30000000ULL | static_cast<u64>(batchVerts);
    u32* words = reinterpret_cast<u32*>(pkt);
    words[2] = 0;
    words[3] = (batchVerts << 16) | slotOffset | vifOp;
    pkt += 2;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_SubmitIm3d(Timer2Im3dStreams* streams, u32 count, u32 mask) {
    FUN_002f8710();
    FlushGsRegQueue();

    Timer2RenderContext* ctx = reinterpret_cast<Timer2RenderContext*>(D_004882A4);
    Timer2SlotLayout slotLayout;
    FUN_001cfae0(&slotLayout, ctx->slotInfo, mask, 0);

    u32 offset = 0;
    u32 numBatches = 0;
    while (offset != count) {
        u32 next = offset + slotLayout.maxVerts;
        offset = (next < count) ? (next - 2) : count;
        numBatches++;
    }

    u32 qwPerBatch = 3;
    for (u32 m = mask; m != 0; m >>= 1) {
        qwPerBatch += (m & 1);
    }

    u32 totalQwords = qwPerBatch * numBatches + 3;
    u64* cur = GsBuffer.GetPacketCursor();
    u64* pkt = NULL;
    if (GsBuffer_GetFreeSpace(&GsBuffer) >= totalQwords * 16) {
        GsBuffer.AdvancePacketCursor(totalQwords * 16);
        pkt = cur;
    }

    u32* words = reinterpret_cast<u32*>(pkt);
    pkt[0] = 0x30000000ULL;
    words[2] = 0x20000000;
    words[3] = 0x40404040;
    pkt[2] = 0x10000001ULL;
    words[6] = 0;
    words[7] = 0x30000000;
    Timer2Vec4 zeroVec;
    FUN_0039cd88(0.0f, 0.0f, 0.0f, 0.0f, &zeroVec);
    *reinterpret_cast<Timer2Vec4*>(pkt + 4) = zeroVec;
    pkt += 6;

    offset = 0;
    while (offset != count) {
        u32 batchVerts = slotLayout.maxVerts;
        u32 nextOffset = (offset + slotLayout.maxVerts) - 2;
        if (offset + slotLayout.maxVerts >= count) {
            batchVerts = count - offset;
            nextOffset = count;
        }

        words = reinterpret_cast<u32*>(pkt);
        pkt[0] = 0x10000001ULL;
        words[2] = 0;
        words[3] = (slotLayout.slotOffsets[0] - 1) | 0x6C018000;
        words[4] = 0;
        words[5] = 0;
        words[6] = batchVerts;
        words[7] = batchVerts | 0x8000;
        pkt += 4;

        if ((mask & 0x01) != 0) {
            EmitIm3dAttr(pkt, streams->stream[0], offset, batchVerts, slotLayout.slotOffsets[0], 0x7C008000);
        }
        if ((mask & 0x02) != 0) {
            EmitIm3dAttr(pkt, streams->stream[1], offset, batchVerts, slotLayout.slotOffsets[1], 0x6C008000);
        }
        if ((mask & 0x04) != 0) {
            EmitIm3dAttr(pkt, streams->stream[3], offset, batchVerts, slotLayout.slotOffsets[2], 0x7C008000);
        }
        if ((mask & 0x08) != 0) {
            EmitIm3dAttr(pkt, streams->stream[2], offset, batchVerts, slotLayout.slotOffsets[3], 0x6C008000);
        }
        if ((mask & 0x10) != 0) {
            EmitIm3dAttr(pkt, streams->stream[4], offset, batchVerts, slotLayout.slotOffsets[4], 0x6C008000);
        }
        if ((mask & 0x20) != 0) {
            EmitIm3dAttr(pkt, streams->stream[5], offset, batchVerts, slotLayout.slotOffsets[5], 0x6C008000);
        }

        words = reinterpret_cast<u32*>(pkt);
        pkt[0] = 0x10000000ULL;
        words[2] = 0;
        words[3] = 0x14000006;
        pkt += 2;
        offset = nextOffset;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f8250);
#endif

#ifdef NON_MATCHING
static inline void EmitDmaCallFlushe(u32 addr) {
    u64* p = (u64*)GsBuffer.unk18;
    *p++ = ((u64)addr << 32) | 0x50000000ULL;
    GsBuffer.unk18 = (u32)p;
    *p++ = 0x1000000000000000ULL;
    GsBuffer.unk18 = (u32)p;
}

static inline u32 VuCodeOffset(const u8* sym) {
    return ((u32)sym - (u32)VU1MicrocodeStart) >> 3;
}

static inline u32 VuDataOffset(const u8* sym) {
    return ((u32)sym - (u32)VU1DataStart) >> 4;
}

static inline void QueueGsReg(u64 val, u64 reg) {
    u32 idx = GsRegQueueCount;
    D_00729510Regs[idx].val = val;
    D_00729510Regs[idx].reg = reg;
    GsRegQueueCount = idx + 1;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_FlushRenderState(void) {
    if ((D_004882A0 & 0x1) != 0) {
        Timer2RenderContext* context = reinterpret_cast<Timer2RenderContext*>(D_004882A4);
        EmitDmaCallFlushe(reinterpret_cast<u32>(context->packet));
        Timer2PluginNode* listEnd = &context->pluginList;
        for (Timer2PluginNode* node = listEnd->next; node != listEnd; node = node->next) {
            if (node->onContextChange != NULL) {
                node->onContextChange(context, node->arg1, node->arg2);
            }
        }
    }

    if ((D_004882A0 & 0x2) != 0) {
        EmitDmaCallFlushe(static_cast<u32>(D_004882A8));
    }

    if ((D_004882A0 & 0x4) != 0) {
        struct SlotHeader {
            u64 q[6];
        };

        Timer2RenderContext* context = reinterpret_cast<Timer2RenderContext*>(D_004882A4);
        Timer2SlotLayout slotLayout;
        FUN_001cfae0(&slotLayout, context->slotInfo, D_004882AC, D_004882B0);

        u64* p = GsBuffer.GetPacketCursor();
        *p++ = 0x10000003ULL;
        GsBuffer.SetPacketCursor(p);
        *p++ = 0x1000000000000000ULL;
        GsBuffer.SetPacketCursor(p);

        SlotHeader* dst = NULL;
        if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x30) {
            GsBuffer.AdvancePacketCursor(0x30);
            dst = reinterpret_cast<SlotHeader*>(p);
        }
        dst->q[0] = static_cast<u64>(slotLayout.tag0) |
                    (static_cast<u64>(slotLayout.tag1) << 32);
        dst->q[1] = static_cast<u64>(slotLayout.tag2) |
                    (static_cast<u64>(slotLayout.tag3) << 32);
        dst->q[2] = static_cast<u64>(slotLayout.slotOffsets[0]) |
                    (static_cast<u64>(slotLayout.slotOffsets[1]) << 32);
        dst->q[3] = static_cast<u64>(slotLayout.slotOffsets[2]) |
                    (static_cast<u64>(slotLayout.slotOffsets[3]) << 32);
        dst->q[4] = static_cast<u64>(slotLayout.slotOffsets[4]) |
                    (static_cast<u64>(slotLayout.slotOffsets[5]) << 32);
        dst->q[5] = static_cast<u64>(slotLayout.unk28) |
                    (static_cast<u64>(slotLayout.unk2C) << 32);
    }

    if ((D_004882A0 & 0x1) != 0) {
        Timer2RenderContext* context = reinterpret_cast<Timer2RenderContext*>(D_004882A4);
        Timer2PluginNode* listEnd = &context->pluginList;
        for (Timer2PluginNode* node = listEnd->next; node != listEnd; node = node->next) {
            if (node->onPluginInit != NULL) {
                node->onPluginInit(node->vuAddr, node->arg1, node->arg2);
            }
        }
    } else if ((D_004882A0 & 0x10) != 0) {
        Timer2RenderContext* context = reinterpret_cast<Timer2RenderContext*>(D_004882A4);
        Timer2PluginNode* listEnd = &context->pluginList;
        for (Timer2PluginNode* node = listEnd->next; node != listEnd; node = node->next) {
            if (node->onPluginUpdate != NULL) {
                node->onPluginUpdate(node->vuAddr, node->arg1, node->arg2);
            }
        }
    }

    if ((D_004882A0 & 0x11) != 0 && (D_004882A0 & 0x600) != 0x600) {
        u32 viewCode = 0;
        u32 instanceCode = 0;
        if ((D_004882A0 & 0x400) == 0) {
            viewCode = 0x14000000U | VuCodeOffset(D_002AC4D8);
        }
        if ((D_004882A0 & 0x200) == 0) {
            instanceCode = 0x14000000U | VuCodeOffset(D_002AC380);
        }
        u64* p = GsBuffer.GetPacketCursor();
        *p++ = 0x10000000ULL;
        GsBuffer.SetPacketCursor(p);
        *p++ = (static_cast<u64>(instanceCode) << 32) | static_cast<u64>(viewCode);
        GsBuffer.SetPacketCursor(p);
    }

    if ((D_004882A0 & 0x2000) != 0) {
        u32* const* entry = reinterpret_cast<u32* const*>(D_00742AB0[D_004CD57C]);
        u64* p = GsBuffer.GetPacketCursor();
        p[0] = (static_cast<u64>(*entry[0]) << 32) | 0x50000000ULL;
        p[1] = 0x10000000ULL;
        p[2] = (static_cast<u64>(*entry[1]) << 32) | 0x50000000ULL;
        p[3] = 0;
        p[4] = (static_cast<u64>(*entry[2]) << 32) | 0x50000000ULL;
        p[5] = 0;
        GsBuffer.SetPacketCursor(p + 6);
    }

    if ((D_004882A0 & 0x8) != 0) {
        u64* p = GsBuffer.GetPacketCursor();
        *p++ = 0x10000005ULL;
        GsBuffer.SetPacketCursor(p);
        *p++ = (static_cast<u64>(0x6C050000U | VuDataOffset(D_00494AC0)) << 32) | 0x10000000ULL;
        GsBuffer.SetPacketCursor(p);

        Timer2CtrlBlock* dst = NULL;
        if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x50) {
            GsBuffer.AdvancePacketCursor(0x50);
            dst = reinterpret_cast<Timer2CtrlBlock*>(p);
        }
        *dst = D_00742AE0;
    }

    if ((D_004882A0 & 0x1000) != 0) {
        u64* p = GsBuffer.GetPacketCursor();
        p[0] = 0x10000000ULL;
        p[1] = 0x10000000ULL;
        p[2] = 0x10000005ULL;
        p[3] = (static_cast<u64>(0x6C040000U | VuDataOffset(D_00494870)) << 32) | 0x01000101ULL;
        *reinterpret_cast<CMatrix*>(p + 4) = D_00520920;
        p[12] = static_cast<u64>(0x14000000U | VuCodeOffset(D_002AC5A8));
        p[13] = 0;
        p[14] = 0x10000001ULL;
        p[15] = (static_cast<u64>(0x6C010000U | VuDataOffset(D_00494BC0)) << 32) | 0x10000000ULL;
        *reinterpret_cast<Timer2Vec4*>(p + 16) = D_00520AC0;
        GsBuffer.SetPacketCursor(p + 18);
    }

    if ((D_004882A0 & 0x800) != 0) {
        u64* p = GsBuffer.GetPacketCursor();
        p[0] = 0x10000000ULL;
        p[1] = 0x10000000ULL;
        p[2] = 0x10000005ULL;
        p[3] = (static_cast<u64>(0x6C040000U | VuDataOffset(D_00494830)) << 32) | 0x01000101ULL;
        *reinterpret_cast<CMatrix*>(p + 4) = D_005208E0;
        p[12] = static_cast<u64>(0x14000000U | VuCodeOffset(D_002AC5A8));
        p[13] = 0;
        p[14] = 0x10000006ULL;
        p[15] = static_cast<u64>(0x6C060000U | VuDataOffset(D_00494B60)) << 32;
        GsBuffer.SetPacketCursor(p + 16);

        Timer2Vec4* dst = NULL;
        if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x60) {
            GsBuffer.AdvancePacketCursor(0x60);
            dst = reinterpret_cast<Timer2Vec4*>(p + 16);
        }
        for (u32 i = 0; i < 6; i++) {
            dst[i] = D_005209A0[i];
        }
    }

    if ((D_004882A0 & 0x400) != 0) {
        u64* p = GsBuffer.GetPacketCursor();
        p[0] = 0x10000001ULL;
        p[1] = (static_cast<u64>(0x6C010000U | VuDataOffset(D_004949B0)) << 32) | 0x10000000ULL;
        *reinterpret_cast<Timer2Vec4*>(p + 2) = D_00520990;
        p[4] = 0x10000000ULL;
        p[5] = 0x10000000ULL;
        p[6] = 0x10000005ULL;
        p[7] = (static_cast<u64>(0x6C040000U | VuDataOffset(D_004947F0)) << 32) | 0x01000101ULL;
        *reinterpret_cast<CMatrix*>(p + 8) = *reinterpret_cast<const CMatrix*>(D_005208A0);
        p[16] = static_cast<u64>(0x14000000U | VuCodeOffset(D_002AC548));
        p[17] = 0;
        GsBuffer.SetPacketCursor(p + 18);
    }

    if ((D_004882A0 & 0x200) != 0 && D_004882B0 == 0) {
        u64* p = GsBuffer.GetPacketCursor();
        if (D_004882B8 == 0) {
            p[0] = 0x10000005ULL;
            p[1] = 0x6C04800001000101ULL;
            *reinterpret_cast<CMatrix*>(p + 2) = *reinterpret_cast<const CMatrix*>(D_00520860);
            p[10] = static_cast<u64>(0x14000000U | VuCodeOffset(D_002AC310));
            p[11] = 0;
            GsBuffer.SetPacketCursor(p + 12);
        } else {
            p[0] = (static_cast<u64>(static_cast<u32>(D_004882B8)) << 32) | 0x30000004ULL;
            p[1] = 0x6C04800000000000ULL;
            p[2] = 0x10000000ULL;
            p[3] = static_cast<u64>(0x14000000U | VuCodeOffset(D_002AC310));
            GsBuffer.SetPacketCursor(p + 4);
        }
    }

    if ((D_004882A0 & 0x80) != 0) {
        QueueGsReg(D_004882E0[0], 6);
    }
    if ((D_004882A0 & 0x100) != 0) {
        QueueGsReg(D_004882E8, 7);
    }
    if ((D_004882A0 & 0x20) != 0) {
        QueueGsReg(D_004882F0[0], 0x14);
    }
    if ((D_004882A0 & 0x40) != 0) {
        QueueGsReg(D_004882F8, 0x15);
    }
    D_004882A0 &= 0x80000000U;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f8710);
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F9380);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_UpdateIm3dClipMatrix(void) {
    CMatrix viewProjection;
    CMatrix clipMatrix;

    Timer2_QueueEndMarker();
    FUN_001aa9c0(&viewProjection, &D_005208E0, reinterpret_cast<const CMatrix*>(D_005208A0));
    FUN_001aa9c0(&clipMatrix, &viewProjection, reinterpret_cast<const CMatrix*>(D_00520860));
    FUN_001aa998(&D_00520A80, &clipMatrix);

    if ((D_004882A0 & 0x80) != 0) {
        QueueGsReg(D_004882E0[0], 6);
    }
    if ((D_004882A0 & 0x100) != 0) {
        QueueGsReg(D_004882E8, 7);
    }
    if ((D_004882A0 & 0x20) != 0) {
        QueueGsReg(D_004882F0[0], 0x14);
    }
    if ((D_004882A0 & 0x40) != 0) {
        QueueGsReg(D_004882F8, 0x15);
    }
    FlushGsRegQueue();
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9388);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_ClipAndDrawLine(s32 context, s32 primType, Timer2Im3dVertex* vertex0, Timer2Im3dVertex* vertex1) {
    Timer2Im3dVertex* source[2];
    source[0] = vertex0;
    source[1] = vertex1;
    Timer2ClipVertex clip[2];
    for (u32 i = 0; i < 2; i++) {
        Timer2Im3dVertex* vertex = source[i];
        clip[i].pos.x = vertex->x;
        clip[i].pos.y = vertex->y;
        clip[i].pos.z = vertex->z;
        clip[i].pos.w = 1.0f;
        u32* colorWords = reinterpret_cast<u32*>(&clip[i].color);
        colorWords[0] = vertex->r;
        colorWords[1] = vertex->g;
        colorWords[2] = vertex->b;
        colorWords[3] = vertex->a;
        Vec4fFromInt(&clip[i].color);
        clip[i].uv.x = vertex->u;
        clip[i].uv.y = vertex->v;
        clip[i].uv.z = 1.0f;
        Timer2Vec4 clipPos;
        FUN_001aaa38(&clipPos, &D_00520A80, &clip[i].pos);
        clip[i].pos = clipPos;
        clip[i].outcode = Vec4f_ClipFlags(&clip[i]);
    }

    u32 mask = 0x3F;
    Timer2Vec4* plane = D_005209A0;
    for (u32 i = 0; i < 7; i++) {
        u32 outcode0 = clip[0].outcode;
        u32 outcode1 = clip[1].outcode;
        if ((outcode0 & outcode1 & mask) != 0) {
            return;
        }
        u32 outside = (outcode0 | outcode1) & mask;
        if (outside == 0) {
            Timer2_EmitIm3dLine(context, primType, &clip[0], &clip[1]);
            return;
        }
        if ((outside & (1U << i)) != 0) {
            Timer2_ClipLineAgainstPlane(&clip[0], &clip[1], plane, 1U << i);
        }
        mask = (mask << 1) & 0x3F;
        plane++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f95e0);
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F97E0);

#ifdef NON_MATCHING
extern "C" void Timer2_NoOp(void) __asm__("FUN_002f97e8");
void Timer2_NoOp(void) {
}
#else
extern "C" {
void FUN_002f97e8(void) {
}
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_ClipLineAgainstPlane(Timer2ClipVertex* vertex0, Timer2ClipVertex* vertex1,
                                 const Timer2Vec4* plane, u32 mask) {
    f32 distance0 = vertex0->pos.x * plane->x + vertex0->pos.y * plane->y +
                    vertex0->pos.w * plane->z + plane->w;
    f32 distance1 = vertex1->pos.x * plane->x + vertex1->pos.y * plane->y +
                    vertex1->pos.w * plane->z + plane->w;

    bool vertex0Outside = (vertex0->outcode & mask) != 0;
    Timer2ClipVertex* outside = vertex0Outside ? vertex0 : vertex1;
    Timer2ClipVertex* inside = vertex0Outside ? vertex1 : vertex0;
    f32 outsideDistance = vertex0Outside ? distance0 : distance1;
    f32 insideDistance = vertex0Outside ? distance1 : distance0;

    f32 blend = -insideDistance / (outsideDistance - insideDistance);
    f32 oneMinusBlend = 1.0f - blend;

    Timer2ClipVertex clipped;
    Timer2Vec4 scaledInside;
    Timer2Vec4 scaledOutside;

    Vec4f_Scale(oneMinusBlend, &scaledInside, &inside->pos);
    Vec4f_Scale(blend, &scaledOutside, &outside->pos);
    Vec4fAdd(&clipped.pos, &scaledInside, &scaledOutside);

    Vec4f_Scale(oneMinusBlend, &scaledInside, &inside->color);
    Vec4f_Scale(blend, &scaledOutside, &outside->color);
    Vec4fAdd(&clipped.color, &scaledInside, &scaledOutside);

    Vec4f_Scale(oneMinusBlend, &scaledInside, &inside->uv);
    Vec4f_Scale(blend, &scaledOutside, &outside->uv);
    Vec4fAdd(&clipped.uv, &scaledInside, &scaledOutside);

    *outside = clipped;
    outside->outcode = Vec4f_ClipFlags(outside);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f97f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_EmitIm3dLine(s32 context, s32 primType, Timer2ClipVertex* vertex0, Timer2ClipVertex* vertex1) {
    Timer2ClipVertex* vertices[2];
    vertices[0] = vertex0;
    vertices[1] = vertex1;

    u64* cursor = GsBuffer.GetPacketCursor();
    u64* packet = NULL;
    if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x90) {
        GsBuffer.AdvancePacketCursor(0x90);
        packet = cursor;
    }

    packet[0] = 0x10000008ULL;
    packet[1] = 0x5100000810000000ULL;
    packet[2] = 0x1000000000008007ULL;
    packet[3] = 0xE;

    u32 prim = static_cast<u32>(primType);
    if (context != 0) {
        prim |= 0x200;
    } else {
        prim &= ~0x200U;
    }
    prim |= 1;
    packet[4] = static_cast<u64>(prim);
    packet[5] = 0;

    u64* out = packet + 6;
    for (u32 i = 0; i < 2; i++) {
        Timer2ClipVertex* vertex = vertices[i];
        Timer2Vec4 color = vertex->color;
        Timer2Vec4 screenPos;
        FUN_001aaa38(&screenPos, &D_00520920, &vertex->pos);
        f32 invW = 1.0f / screenPos.w;
        Timer2Vec4 scaled;
        Vec4f_Scale(invW, &scaled, &screenPos);
        screenPos = scaled;
        Vec4f_Scale(invW, &scaled, &vertex->uv);
        Timer2Vec4 stq = scaled;
        Vec4f_FloatToFixed4(&screenPos);
        Vec4fToInt(&color);

        const u32* stqWords = reinterpret_cast<const u32*>(&stq);
        const u8* colorBytes = reinterpret_cast<const u8*>(&color);
        const u32* posWords = reinterpret_cast<const u32*>(&screenPos);

        out[0] = (static_cast<u64>(stqWords[1]) << 32) | static_cast<u64>(stqWords[0]);
        out[1] = 2;
        out[2] = (static_cast<u64>(stqWords[2]) << 32) |
                 (static_cast<u64>(colorBytes[12]) << 24) |
                 (static_cast<u64>(colorBytes[8]) << 16) |
                 (static_cast<u64>(colorBytes[4]) << 8) |
                 static_cast<u64>(colorBytes[0]);
        out[3] = 1;
        out[4] = (static_cast<u64>(posWords[2] >> 4) << 32) |
                 0xFF00000000000000ULL |
                 (static_cast<u64>(posWords[1]) << 16) |
                 static_cast<u64>(posWords[0]);
        out[5] = 4;
        out += 6;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9aa0);
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F9CE0);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_QueueEndMarker(void) {
    u64* packet = reinterpret_cast<u64*>(GsBuffer.unk18);
    packet[0] = 0x10000000ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(packet + 1);
    packet[1] = 0x1300000000000000ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(packet + 2);
}
#else
extern "C" void FUN_002f9ce8(void) {
    u64 *p = (u64*)GsBuffer.unk18;
    *p = 0x10000000ULL;
    p++;
    GsBuffer.unk18 = (u32)p;
    *p = 0x1300000000000000ULL;
    GsBuffer.unk18 = (u32)(p + 1);
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_UpdateViewportMatrices(void) {
    CMatrix projection;
    CMatrix viewport;
    CMatrix combined;
    CMatrix viewProjection;

    IdentityPtr(&projection);
    IdentityPtr(&viewport);
    FUN_003fa060(D_00742AC0[2], D_00742AC0[3], D_00742AC0[0], D_00742AC0[1], &projection);
    f32 subpixelScale = static_cast<f32>((1 << (D_004CD578 & 0x1F)) - 1);
    FUN_003f9fa0(
        -D_004882C0[D_004882D0] * subpixelScale + subpixelScale,
        -D_004882C8[D_004882D0] * subpixelScale + subpixelScale,
        0.0f,
        0.0f,
        &viewport,
        D_00742AD0);
    FUN_001aa9c0(&viewProjection, &viewport, &projection);
    FUN_001aa9c0(&combined, &viewProjection, reinterpret_cast<const CMatrix*>(D_005208A0));
    FUN_001aa998(reinterpret_cast<CMatrix*>(D_00520A00), &combined);
    FUN_001aa9c0(&combined, &viewport, &projection);
    FUN_001aa998(&D_00520A40, &combined);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9d20);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (empty stub)
extern "C" void Timer2_EmptyHook(void) __asm__("FUN_002f9e68");
void Timer2_EmptyHook(void) {
}
#else
extern "C" {
void FUN_002f9e68(void) {
}
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_ProjectPointToScreen(f32 x, f32 y, f32 z,
                                 f32* outX, f32* outY, f32* outW, f32* outZ) {
    Timer2Vec4 point;
    Timer2Vec4 projected;
    point.x = x;
    point.y = y;
    point.z = z;
    point.w = 1.0f;
    FUN_001aaa38(&projected, D_00520A00, &point);
    point = projected;
    *outW = point.w;
    if (point.w <= 0.0f) {
        *outZ = 0.0f;
        *outW = 0.0f;
        *outY = 0.0f;
        *outX = 0.0f;
    } else {
        FUN_0039cda0(1.0f / point.w, &point);
        *outX = point.x;
        *outY = point.y;
        *outZ = point.z;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9e70);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
void Timer2_ProjectDepthToInt(f32 depth) {
    f32 numerator = D_00520A40.f28 * depth + D_00520A40.f38;
    f32 denominator = D_00520A40.f2c * depth;
    FloatToInt(numerator / denominator);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9f58);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_UploadRangeTransform(f32 x, f32 y, f32 z) {
    Timer2_FlushRenderState();

    u64* cursor = GsBuffer.GetPacketCursor();
    *cursor++ = 0x10000003ULL;
    GsBuffer.SetPacketCursor(cursor);
    *cursor++ = 0x6C02800000000000ULL;
    GsBuffer.SetPacketCursor(cursor);

    Timer2RangeTransform* transform = NULL;
    if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x30) {
        GsBuffer.AdvancePacketCursor(0x30);
        transform = reinterpret_cast<Timer2RangeTransform*>(cursor);
    }

    transform->offset.w = 1.0f;
    transform->scale.w = 1.0f;
    f32 scaleX = (x - -x) / 65535.0f;
    f32 scaleY = (y - -y) / 65535.0f;
    f32 scaleZ = (z - -z) / 65535.0f;
    transform->scale.x = scaleX;
    transform->scale.y = scaleY;
    transform->scale.z = scaleZ;
    transform->offset.x = -x - scaleX * -32768.0f;
    transform->offset.y = -y - scaleY * -32768.0f;
    transform->offset.z = -z - scaleZ * -32768.0f;
    transform->pad20 = 0;
    transform->pad24 = 0;
    transform->pad28 = 0;
    transform->vifCode = 0x14000000;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9fa0);
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002FA0F8);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_SetTextureBase(s32 tbp) {
    D_00742B30[0].f00 = static_cast<u32>(tbp);
}
#else
extern "C" void FUN_002fa118(s32 v) {
    D_00742B30[0].f00 = (u32)v;
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 Timer2_GetTextureBase(void) {
    return static_cast<s32>(D_00742B30[0].f00);
}
#else
extern "C" s32 FUN_002fa128(void) {
    return (s32)D_00742B30[0].f00;
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_ResetMatrices(s32 reset, s32 tag) {
    if (tag == 0xFFFF && reset != 0) {
        IdentityPtr(D_00520860);
        IdentityPtr(D_005208A0);
        IdentityPtr(&D_005208E0);
        IdentityPtr(&D_00520920);
        for (s32 i = 0; i < 6; i++) {
            IdentityU64(&D_005209A0[i]);
        }
        IdentityPtr(D_00520A00);
        IdentityPtr(&D_00520A40);
        IdentityPtr(&D_00520A80);
        for (s32 i = 0; i < 3; i++) {
            IdentityPtr(&D_00520AD0[i]);
        }
        for (s32 i = 0; i < 3; i++) {
            IdentityPtr(&D_00520B90[i]);
        }
        for (s32 i = 0; i < 3; i++) {
            IdentityPtr(&D_00520C50[i]);
        }
        IdentityPtr(D_00520D10);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002fa138);
#endif

void FUN_002fa2a0(void) {
    Timer2_ResetMatrices(1, 0xFFFF);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (1 hazard nop diff only)
s32 Timer2_GetProgressTier(void) {
    s32 tier = 0;
    if (CStats::IndustrialPassed != 0 || D_00488320 != 0) {
        tier = 1;
    }
    if (CStats::CommercialPassed != 0 || D_00488324 != 0) {
        tier = 2;
    }
    if (CStats::SuburbanPassed != 0 || D_00488328 != 0) {
        tier = 3;
    }
    if (CStats::GetPercentageProgress() >= 100.0f || D_0048832C != 0 || D_0048A624 != 0) {
        tier = 4;
    }
    return tier;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002fa2c0);
#endif
