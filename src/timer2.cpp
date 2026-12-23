#include "common.h"
#include "timer2.h"
#include "misc_00408380.h"
#include "CMatrix.h"
#include "CStats.h"

extern "C" {
    extern u32 Timer2_RenderStateFlags __asm__("D_004882A0");
    extern s32 Timer2_CurrentContext __asm__("D_004882A4");
    extern s32 Timer2_ShaderProgram __asm__("D_004882A8");
    extern s32 Timer2_RenderMode __asm__("D_004882AC");
    extern s32 Timer2_EnableFlagState __asm__("D_004882B0");
    extern u32 Timer2_BackgroundColor __asm__("D_004882B4");
    extern s32 Timer2_InstanceMatrixPtr __asm__("D_004882B8");
    extern f32 Timer2_SubpixelOffsetX[] __asm__("D_004882C0");
    extern f32 Timer2_RenderRectParamA __asm__("D_004882C4");
    extern f32 Timer2_SubpixelOffsetY[] __asm__("D_004882C8");
    extern f32 Timer2_RenderRectParamB __asm__("D_004882CC");
    extern s32 Timer2_SubpixelMode __asm__("D_004882D0");
    extern u8* Timer2_ClutData[2] __asm__("D_00488300");
    extern u32 GsRegQueueCount __asm__("D_00488308");
    extern s32 Timer2_PendingDmaCall __asm__("D_0048830C");
    extern Timer2CtrlBlock* Timer2_ActiveCtrlBlock __asm__("D_00488310");
    extern s32 Timer2_DisableStateFlag2 __asm__("D_00488314");
    extern s32 Timer2_UseSecondaryUpload __asm__("D_00488318");
    extern u32 Timer2_InstanceData __asm__("D_004882DC");
    extern u64 Timer2_TexRegisters[] __asm__("D_004882E0");
    extern u64 Timer2_TexRegister1 __asm__("D_004882E8");
    extern u64 Timer2_TexLodRegisters[] __asm__("D_004882F0");
    extern u64 Timer2_TexLodRegister1 __asm__("D_004882F8");
    extern s32 Timer2_MatrixDirtyMask __asm__("D_004882D4");
    extern Timer2VUState* Timer2_VUState __asm__("D_004882D8");
    extern Timer2FlagPair Timer2_TexDirtyFlags __asm__("D_004B4C08");
    extern Timer2FlagPair Timer2_TexFilterDirtyFlags __asm__("D_004B4CC8");
    extern Timer2GsRegTable Timer2_FrameBufferRegs __asm__("D_004B4CD0");
    extern Timer2GsRegTable Timer2_ZBufferRegs __asm__("D_004B4CE0");
    extern f32 Timer2_RenderRectParams[4] __asm__("D_004CD570");
    extern s32 Timer2_SubpixelBits __asm__("D_004CD578");
    extern s32 Timer2_IndustrialPassedOverride __asm__("D_00488320");
    extern s32 Timer2_CommercialPassedOverride __asm__("D_00488324");
    extern s32 Timer2_SuburbanPassedOverride __asm__("D_00488328");
    extern s32 Timer2_ProgressCompleteOverride __asm__("D_0048832C");
    extern s32 Timer2_AllMissionsCompleteOverride __asm__("D_0048A624");
    extern u8* Timer2_ShaderStarter __asm__("D_004CD56C");
    extern s32 Timer2_BlendFlag __asm__("D_004CD57C");
    extern s32 Timer2_LastVisibility __asm__("D_004CD580");
    extern void* Timer2_ProgramCallbackSets[4] __asm__("D_00742AB0");
    extern u8 Timer2_InstanceMatrixData[] __asm__("D_00520860");
    extern Timer2MatBlock Timer2_ProjectionParams __asm__("D_00520A40");
    extern GsBuffer00520F90 GsBuffer __asm__("D_00520F90");
    extern Timer2GsRegPair Timer2_GsRegQueue[] __asm__("D_00729510");
    extern f32 Timer2_SavedRenderRect[4] __asm__("D_00742AD0");
    extern f32 Timer2_ViewportParams[4] __asm__("D_00742AC0");
    extern u64 Timer2_TextureCacheKeys[2] __asm__("D_00742B50");
    extern u8 Timer2_VU1DataBase[] __asm__("D_004947B0");
    extern u8 Timer2_VU1Data_ViewMatrix[] __asm__("D_004947F0");
    extern u8 Timer2_VU1Data_Projection[] __asm__("D_00494830");
    extern u8 Timer2_VU1Data_RenderRect[] __asm__("D_00494870");
    extern u8 Timer2_VU1Data_ViewVector[] __asm__("D_004949B0");
    extern u8 Timer2_VU1Data_TexMatrix[] __asm__("D_00494A70");
    extern u8 Timer2_VU1Data_Ctrl[] __asm__("D_00494AC0");
    extern u8 Timer2_VU1Data_ProjectionExtra[] __asm__("D_00494B60");
    extern u8 Timer2_VU1Data_RenderRectExtra[] __asm__("D_00494BC0");
    extern Timer2Pair32 Timer2_TextureBases[2] __asm__("D_00742B30");
    extern Timer2Pair32 Timer2_ClutBases[2] __asm__("D_00742B40");
    extern u8 Timer2_VU1Code_Instance[] __asm__("D_002AC310");
    extern u8 Timer2_VU1Code_InstanceAlt[] __asm__("D_002AC380");
    extern u8 Timer2_VU1Code_View[] __asm__("D_002AC4D8");
    extern u8 Timer2_VU1Code_Camera[] __asm__("D_002AC548");
    extern u8 Timer2_VU1Code_RenderRect[] __asm__("D_002AC5A8");
    extern u8 Timer2_VU1Code_StateOff[] __asm__("D_002AC820");
    extern u8 Timer2_VU1Code_StateOn[] __asm__("D_002AC878");
    extern u8 Timer2_VU1CodeBase[] __asm__("func_002AC130");
    extern Timer2CtrlBlock Timer2_CtrlBlock __asm__("D_00742AE0");
    extern Timer2RegBlock Timer2_RegBlock __asm__("D_00742B10");

    void* CMatrix_Copy(void* dst, const void* src) __asm__("FUN_001aa998");
    void CMatrix_Multiply(void* out, const void* a, const void* b) __asm__("FUN_001aa9c0");
    void Timer2_PushNodePool(Timer2NodePool* pool, u32* link) __asm__("FUN_002f4ef8");
    void Timer2_Initialise(void) __asm__("FUN_002f4fa0");
    void Timer2_EmitCameraPacket(Timer2Pair32* textureBase0, Timer2Pair32* clutBase0,
                                 Timer2Pair32* textureBase1, Timer2Pair32* clutBase1) __asm__("FUN_002f53d8");
    void Timer2_EmitFlusha(void) __asm__("FUN_002f5520");
    void Timer2_SetInstanceMatrix(const void* matrix) __asm__("FUN_002f5560");
    void Timer2_SetProjection(f32 viewWindowX, f32 viewWindowY, f32 nearZ, f32 farZ) __asm__("FUN_002f57a0");
    void Timer2_SetRenderRect(const Timer2Vec4* rect, s32 c, f32 a, f32 b) __asm__("FUN_002f5a18");
    void Timer2_SetRenderRectParams(f32 a, f32 b) __asm__("FUN_002f5c38");
    void Timer2_SetSubpixelMode(s32 v) __asm__("FUN_002f5c80");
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
    void Timer2_SetGifTagFlag(s32 idx, u32 mask, s32 enable) __asm__("FUN_002f6268");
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
    void Timer2_ClearRenderFlags(u32 mask) __asm__("FUN_002f73c0");
    void Timer2_ResetCallbackState(void) __asm__("FUN_002f73d8");
    s32 Timer2_GetLastVisibility(void) __asm__("FUN_002f7420");
    s32 Timer2_TestSphereVisibility(const void* shape, s32 flag) __asm__("FUN_002f7430");
    s32 Timer2_TestBoxVisibility(const void* box, s32 flag) __asm__("FUN_002f7528");
    void Timer2_EnableFlag(void) __asm__("FUN_002f8028");
#ifdef NON_MATCHING
    void Timer2_ResetDmaCallState(void) __asm__("FUN_002f8048");
    void Timer2_SetPendingDmaCall(s32 dmaCall) __asm__("FUN_002f8070");
#else
    void Timer2_ResetDmaCallState(void) __asm__("FUN_002f8048");
    void Timer2_SetPendingDmaCall(s32 v) __asm__("FUN_002f8070");
#endif
    void Timer2_DrawModelPacketVariant(void* packet) __asm__("FUN_002f80a0");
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
    u32 Vec4f_CalcOutcode(void* clipVert) __asm__("FUN_0032e508");
    void Timer2_ProjectPointToScreen(f32 x, f32 y, f32 z, f32* outX, f32* outY, f32* outW, f32* outZ) __asm__("FUN_002f9e70");
    void Timer2_ProjectDepthToInt(f32 depth) __asm__("FUN_002f9f58");
    void Timer2_UploadRangeTransform(f32 x, f32 y, f32 z) __asm__("FUN_002f9fa0");
    void Timer2_SetTextureBase(s32 tbp) __asm__("FUN_002fa118");
    s32 Timer2_GetTextureBase(void) __asm__("FUN_002fa128");
    s32 Timer2_GetProgressTier(void) __asm__("FUN_002fa2c0");
    s32 FloatToInt(f32 v) __asm__("FUN_0030c984");
    u32 GsBuffer_GetFreeSpace(void* p) __asm__("FUN_00478628");

    extern s32 Timer2_NodePoolInitialised __asm__("D_00520840");
    extern u8 Timer2_NodePoolStorage[] __asm__("D_00520690");
    extern u8 Timer2_DefaultInstanceMatrixData[] __asm__("D_00520D10");
    extern u32 Timer2_Log2PolyCoeffs[4] __asm__("D_00520D50");
    void* Timer2_InitNodePool(void* p) __asm__("FUN_002f4e70");
    f32 Timer2_Log2(f32 x) __asm__("FUN_002f7008");
    void Timer2_SetZBuffer(s32 idx, u32 zbp, u32 psm, s32 zmsk) __asm__("FUN_002f72c8");
    f32 Vec4fDotProduct(void* a, void* b) __asm__("FUN_0032e3d0");
    void Timer2_SetInstanceMatrixRef(const void* matrix) __asm__("FUN_002f55b0");
    void Timer2_SetCameraMatrix(const CMatrix* cameraMatrix, const CVectorPad* cameraPos) __asm__("FUN_002f5628");
    void Timer2_ResetMatrices(s32 reset, s32 tag) __asm__("FUN_002fa138");
    u8* Timer2_GetNodePool(void) __asm__("FUN_002f4ea8");
    void Timer2_SetDefaultInstanceMatrix(void) __asm__("FUN_002f5608");
    void Timer2_ResetMatricesDefault(void) __asm__("FUN_002fa2a0");

    void Timer2_FlushRenderState(void) __asm__("FUN_002f8710");
    void Timer2_FlushRenderState(void) __asm__("FUN_002f8710");
    void DestroyCallbackNode(void* a) __asm__("FUN_0022f6b8");
    void ResetCallbackNode(void* a) __asm__("FUN_0022f6e8");
    void CMatrix_TransformVec(void* out, void* mat, void* vec) __asm__("FUN_001aaa38");
    void Vec4f_ScaleInPlace(f32 scale, void* vec) __asm__("FUN_0039cda0");
    void VU1_UploadMatrixBlock(u32, void*) __asm__("FUN_0030c900");
    void VU1_UploadMatrixPair(u32, void*) __asm__("FUN_0030c940");
    void VU1_SetCullProgram(s32) __asm__("FUN_0030c978");
    void VU1_TestSphere(u32, const void*, s32*, s32*) __asm__("FUN_0030c8a8");
    void VU1_TestBox(u32, const void*, s32*, s32*) __asm__("FUN_0030c8d4");
    void Vec4fNormalise(void*) __asm__("FUN_0032e440");
    void BuildTextureUploadPacketPrimary(void* pkt, u32 psm, u32 w, u32 h, u32 size, u8* data, u32 tbp) __asm__("FUN_00266608");
    void BuildTextureUploadPacketSecondary(void* pkt, u32 psm, u32 w, u32 h, u32 size, u8* data, u32 tbp) __asm__("FUN_003298d8");
    void TextureUploadCache_Commit(s32, s32) __asm__("FUN_0047a850");
    void Timer2_UpdateMatrices(void) __asm__("FUN_002f7620");
    extern u8 Timer2_VU1Data_SphereTest0[] __asm__("func_002D21E0");
    extern u8 Timer2_VU1Data_SphereTest1[] __asm__("D_002D21F0");
    extern u8 Timer2_VU1Data_BoxTest0[] __asm__("D_002D22C8");
    extern u8 Timer2_VU1Data_BoxTest1[] __asm__("D_002D22D8");
    extern u8 Timer2_VU1Data_CullingMatrices[] __asm__("D_002D2410");
    extern u8 Timer2_VU1Data_CameraMatrix[] __asm__("D_002D2478");
    extern u8 Timer2_VU1Data_InstanceMatrix[] __asm__("D_002D2498");
    extern u8 Timer2_CameraViewMatrixData[] __asm__("D_005208A0");
    extern CMatrix Timer2_ProjectionMatrix __asm__("D_005208E0");
    extern CMatrix Timer2_RenderRectMatrix __asm__("D_00520920");
    extern CMatrix Timer2_CameraTransform __asm__("D_00520960");
    extern Timer2Vec4 Timer2_ClipPlanes[6] __asm__("D_005209A0");
    extern Timer2Vec4 Timer2_ProjectionData __asm__("D_00520990");
    extern u8 Timer2_CombinedMatrixData[] __asm__("D_00520A00");
    extern CMatrix Timer2_ClipMatrix __asm__("D_00520A80");
    extern Timer2Vec4 Timer2_RenderRectAdjust __asm__("D_00520AC0");
    extern CMatrix Timer2_CullingMatrices[3] __asm__("D_00520AD0");
    extern CMatrix Timer2_ExtraMatricesA[3] __asm__("D_00520B90");
    extern CMatrix Timer2_ExtraMatricesB[3] __asm__("D_00520C50");
    void IdentityU64(void* v) __asm__("FUN_002736e0");
    void PlaneFromPointNormal(void* out, void* n, void* p) __asm__("FUN_002736f0");
    void Vec4fAdd(void* out, void* a, void* b) __asm__("FUN_0032e388");
    void Vec4f_Scale(f32 scale, void* out, const void* in) __asm__("FUN_0032e530");
    void Vec4f_Set3(f32 x, f32 y, f32 z, void* out) __asm__("FUN_0039cd68");
    void* IdentityPtr(void* self) __asm__("FUN_003f9e48");
    void RslMatrixSetIdentity(void* mat) __asm__("FUN_003f9e50");
    void RslMatrixSetColumn(f32 x, f32 y, f32 z, f32 w, void* mat, s32 col) __asm__("FUN_003f9ea0");
    void RslMatrixSetTranslate(void* mat, const void* pos) __asm__("FUN_003f9f48");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    u32 RenderStateResource_Alloc(void* buf) __asm__("FUN_0017a080");
    void RenderStateResource_Reset(u32 obj, s32 flag) __asm__("FUN_0017a488");
    void* Starter_Init(void* buf, u32 obj) __asm__("FUN_00102d38");
    void Starter_Clear(void* obj) __asm__("FUN_00102d70");
    void Starter_AddProgram(void* obj, void* arg) __asm__("FUN_00102d80");
    void Starter_BuildPacket(void* obj) __asm__("FUN_00102de0");
    void* RenderProgramSet_Create(void* buf, void* a, void* b, void* c, void* d, void* e, void* f) __asm__("FUN_00371808");
    Timer2VUState* InitCallbackNode(void* buf, void* a, void* b, s32 c) __asm__("FUN_0022f660");
    void Vec4f_Set4(f32 x, f32 y, f32 z, f32 w, void* out) __asm__("FUN_0039cd88");
    void InitTextureUploadCache(s32 a) __asm__("FUN_00329840");
    void InitOcclusionTables(void) __asm__("FUN_003fb408");
    extern u8 Timer2_VU1ProgramDefaultA[] __asm__("D_002AC800");
    extern u8 Timer2_VU1ProgramDefaultB[] __asm__("D_002AD6E0");
    extern u8 Timer2_VU1Program0[] __asm__("D_00368730");
    extern u8 Timer2_VU1Program0DataA[] __asm__("D_00368B60");
    extern u8 Timer2_VU1Program0DataB[] __asm__("D_00368F60");
    extern u8 CGeneral_GetAngleBetweenPoints[];
    extern u8 Timer2_VU1Program1[] __asm__("func_00289360");
    extern u8 Timer2_VU1Program1DataA[] __asm__("D_00289740");
    extern u8 Timer2_VU1Program1DataB[] __asm__("D_00289AF0");
    extern u8 Timer2_VU1Program1Callback[] __asm__("FUN_00289c20");
    extern u8 Timer2_VU1Program2[] __asm__("func_00178A28");
    extern u8 Timer2_VU1Program2DataA[] __asm__("D_00178CE0");
    extern u8 Timer2_VU1Program2DataB[] __asm__("D_00178FA0");
    extern u8 Timer2_VU1Program2Callback[] __asm__("FUN_001790d0");
    extern u8 Timer2_VU1Data_VisibilityTemplate[] __asm__("D_002D2590");
    void RslMatrixSetViewport(f32 nearZ, f32 farZ, f32 offsetX, f32 offsetY, CMatrix* mat, const void* rect) __asm__("FUN_003f9fa0");
    void RslMatrixSetPerspective(f32 nearZ, f32 farZ, f32 viewWindowX, f32 viewWindowY, CMatrix* mat) __asm__("FUN_003fa060");
    s32 Timer2_BuildSlotLayout(Timer2SlotLayout* out, s32 slotInfo, u32 mask, s32 flag) __asm__("FUN_001cfae0");
    void Timer2_BindTexture(s32 idx, s32 psm, u32 logw, u32 logh, u32 mipCount, s32 tcc, u32 texa, u8* data, u32 flags) __asm__("FUN_002f62b8");
    void Timer2_SubmitIm3d(Timer2Im3dStreams* streams, u32 count, u32 mask) __asm__("FUN_002f8250");
    void Timer2_PushNodePoolRaw(u32* node, u32* link) __asm__("FUN_002f4ef8");
    void Timer2_Nop(void) __asm__("FUN_002f7418");
    void Timer2_FlushTexGsRegs(void) __asm__("FUN_002f7908");
    void Timer2_FlushTexGsRegsAlt(void) __asm__("FUN_002f7b30");
    void Timer2_DrawModelPacket(void* packet) __asm__("FUN_002f7d58");
    void Timer2_NoOp(void) __asm__("FUN_002f97e8");
    void Timer2_EmptyHook(void) __asm__("FUN_002f9e68");
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (dead-loop constructor prologue diff only)
void* Timer2_InitNodePool(void* p) {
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
    if (Timer2_NodePoolInitialised == 0) {
        Timer2_InitNodePool(Timer2_NodePoolStorage);
        Timer2_NodePoolInitialised = 1;
    }
    return Timer2_NodePoolStorage;
}
#else
extern "C" u8* Timer2_GetNodePool(void) {
    if (Timer2_NodePoolInitialised == 0) {
        Timer2_InitNodePool(Timer2_NodePoolStorage);
        Timer2_NodePoolInitialised = 1;
    }
    return Timer2_NodePoolStorage;
}
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4EF0);

#ifdef NON_MATCHING
void Timer2_PushNodePool(Timer2NodePool* pool, u32* link) {
    *link = reinterpret_cast<u32>(pool->head);
    pool->head = link;
}
#else
extern "C" void Timer2_PushNodePoolRaw(u32 *node, u32 *link) {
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
    Timer2_InstanceData = RenderStateResource_Alloc(AllocMemory(0x140));
    RenderStateResource_Reset(Timer2_InstanceData, 0);

    Timer2_ShaderStarter = static_cast<u8*>(Starter_Init(AllocMemory(0x60), Timer2_InstanceData));
    Starter_Clear(Timer2_ShaderStarter);
    Starter_AddProgram(Timer2_ShaderStarter, Timer2_VU1ProgramDefaultA);
    Starter_AddProgram(Timer2_ShaderStarter, Timer2_VU1ProgramDefaultB);
    Starter_BuildPacket(Timer2_ShaderStarter);

    Timer2_ProgramCallbackSets[0] = RenderProgramSet_Create(AllocMemory(0x10), Timer2_VU1Program0, Timer2_VU1Program0DataA, Timer2_VU1Program0DataA, Timer2_VU1Program0DataB, Timer2_VU1Program0DataB, CGeneral_GetAngleBetweenPoints);
    Timer2_ProgramCallbackSets[1] = RenderProgramSet_Create(AllocMemory(0x10), Timer2_VU1Program1, Timer2_VU1Program1DataA, Timer2_VU1Program1DataA, Timer2_VU1Program1DataB, Timer2_VU1Program1DataB, Timer2_VU1Program1Callback);
    Timer2_ProgramCallbackSets[3] = RenderProgramSet_Create(AllocMemory(0x10), Timer2_VU1Program2 + 0x18, Timer2_VU1Program2DataA, Timer2_VU1Program2DataA, Timer2_VU1Program2DataB, Timer2_VU1Program2DataB, Timer2_VU1Program2Callback);

    Timer2_VUState = InitCallbackNode(AllocMemory(0x10), Timer2_VU1Data_SphereTest0, Timer2_VU1Data_VisibilityTemplate, 0x180);

    RslMatrixSetIdentity(Timer2_InstanceMatrixData);

    CVectorPad axis;
    Vec4f_Set4(1.0f, 0.0f, 0.0f, 0.0f, &axis);
    Timer2_CameraTransform.right = axis;
    Vec4f_Set4(0.0f, 1.0f, 0.0f, 0.0f, &axis);
    Timer2_CameraTransform.up = axis;
    Vec4f_Set4(0.0f, 0.0f, 1.0f, 0.0f, &axis);
    Timer2_CameraTransform.at = axis;
    Vec4f_Set4(0.0f, 0.0f, 0.0f, 0.0f, &axis);
    Timer2_CameraTransform.pos = axis;

    Timer2_ViewportParams[0] = 1.0f;
    Timer2_ViewportParams[1] = 1.0f;
    Timer2_ViewportParams[2] = 10.0f;
    Timer2_ViewportParams[3] = 1000.0f;

    Timer2_SavedRenderRect[0] = 0.0f;
    Timer2_SavedRenderRect[1] = 0.0f;
    Timer2_SavedRenderRect[2] = 640.0f;
    Timer2_SavedRenderRect[3] = 480.0f;

    Timer2_SubpixelOffsetX[0] = 0.01f;
    Timer2_SubpixelOffsetX[1] = 0.01f;
    Timer2_SubpixelOffsetY[0] = 0.99f;
    Timer2_SubpixelOffsetY[1] = 0.99f;

    Timer2_SubpixelBits = 0x18;
    Timer2_RenderRectParams[2] = 2048.0f;
    Timer2_RenderRectParams[3] = 2048.0f;

    Timer2_CtrlBlock.regs[0].f00 = 0x3000400000008000ULL;
    Timer2_CtrlBlock.regs[1].f00 = 0x3000400000008000ULL;
    Timer2_CtrlBlock.regs[0].f08 = 0x412;
    Timer2_CtrlBlock.regs[0].f0c = 0;
    Timer2_CtrlBlock.regs[1].f08 = 0x412;
    Timer2_CtrlBlock.regs[1].f0c = 0;
    Timer2_CtrlBlock.f34 = 0;

    Timer2_UpdateGifTag(0, 0xC);
    Timer2_UpdateGifTag(1, 0xC);
    Timer2_SetStateMode(1);
    Timer2_SetAlphaTestEnable(0);
    Timer2_SetStateFloat(1.0f);
    Timer2_SetStateFlag2(0, 0);
    Timer2_SetStateFlag2(1, 0);
    Timer2_SetBackgroundColor(0x80808080);

    Timer2_CtrlBlock.f34 &= ~2;
    Timer2_SetGifTagFlag(0, 0x20, 0);
    Timer2_SetGifTagFlag(1, 0x20, 0);
    Timer2_SetShaderProgram(Timer2_ShaderStarter);
    Timer2_SetRenderMode(1);
    Timer2_SetBlendFlag(0);

    Timer2_Log2PolyCoeffs[0] = 0x3E1DB380;
    Timer2_Log2PolyCoeffs[1] = 0xBF847A00;
    Timer2_Log2PolyCoeffs[2] = 0x4041BA98;
    Timer2_Log2PolyCoeffs[3] = 0xC00958B4;

    Timer2_ActiveCtrlBlock = &Timer2_CtrlBlock;
    Timer2_CtrlBlock.f40 = 0.0f;
    Timer2_CtrlBlock.f44 = 0.0f;

    RslMatrixSetIdentity(Timer2_DefaultInstanceMatrixData);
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
    p[1] = (static_cast<u64>(Timer2_InstanceData + 0x10) << 32) | 0x50000000ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(p + 2);
    p[2] = 0x1000000000000000ULL;
    GsBuffer.unk18 = reinterpret_cast<u32>(p + 3);
    Timer2_RenderStateFlags = 0x3E1F;
    Timer2_ResetCounters();
    Timer2_SetRenderFlagDirty();
    if (textureBase0 != NULL) {
        Timer2_TextureBases[0].f00 = textureBase0->f00;
        Timer2_TextureBases[0].f04 = textureBase0->f04;
    }
    if (clutBase0 != NULL) {
        Timer2_ClutBases[0].f00 = clutBase0->f00;
        Timer2_ClutBases[0].f04 = clutBase0->f04;
    }
    if (textureBase1 != NULL) {
        Timer2_TextureBases[1].f00 = textureBase1->f00;
        Timer2_TextureBases[1].f04 = textureBase1->f04;
    }
    if (clutBase1 != NULL) {
        Timer2_ClutBases[1].f00 = clutBase1->f00;
        Timer2_ClutBases[1].f04 = clutBase1->f04;
    }
    Timer2_InstanceMatrixPtr = 0;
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
    CMatrix_Copy(Timer2_InstanceMatrixData, matrix);
    Timer2_InstanceMatrixPtr = 0;
    Timer2_RenderStateFlags |= 0x200;
    Timer2_MatrixDirtyMask |= 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5560);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void Timer2_SetInstanceMatrixRef(const void* matrix) {
    if (matrix != reinterpret_cast<const void*>(Timer2_InstanceMatrixPtr)) {
        Timer2_InstanceMatrixPtr = reinterpret_cast<s32>(matrix);
        CMatrix_Copy(Timer2_InstanceMatrixData, matrix);
        Timer2_RenderStateFlags |= 0x200;
        Timer2_MatrixDirtyMask |= 4;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f55b0);
#endif

void Timer2_SetDefaultInstanceMatrix(void) {
    Timer2_SetInstanceMatrixRef(Timer2_DefaultInstanceMatrixData);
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

    Timer2_CameraTransform.right = cameraMatrix->right;
    Timer2_CameraTransform.up = cameraMatrix->up;
    Timer2_CameraTransform.at = cameraMatrix->at;
    Timer2_CameraTransform.pos = *cameraPos;

    RslMatrixSetIdentity(&orientation);
    RslMatrixSetIdentity(&translation);
    Vec4f_Scale(-1.0f, &negPosition, cameraPos);
    RslMatrixSetTranslate(&translation, &negPosition);
    RslMatrixSetColumn(cameraMatrix->right.x, cameraMatrix->right.y, cameraMatrix->right.z, 0.0f, &orientation, 1);
    RslMatrixSetColumn(cameraMatrix->up.x, cameraMatrix->up.y, cameraMatrix->up.z, 0.0f, &orientation, 2);
    RslMatrixSetColumn(cameraMatrix->at.x, cameraMatrix->at.y, cameraMatrix->at.z, 0.0f, &orientation, 3);
    CMatrix_Multiply(&viewProduct, &orientation, &translation);
    CMatrix_Copy(&view, &viewProduct);
    CMatrix_Copy(Timer2_CameraViewMatrixData, &view);
    Timer2_RenderStateFlags |= 0x400;
    Timer2_MatrixDirtyMask |= 2;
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

    Timer2_ViewportParams[0] = viewWindowX;
    Timer2_ViewportParams[1] = viewWindowY;
    Timer2_ViewportParams[2] = nearZ;
    Timer2_ViewportParams[3] = farZ;

    Vec4f_Set3(1.0f, 0.0f, -1.0f, &n);
    Vec4f_Set3(0.0f, 0.0f, 0.0f, &p);
    PlaneFromPointNormal(&Timer2_ClipPlanes[0], &n, &p);

    Vec4f_Set3(-1.0f, 0.0f, -1.0f, &n);
    Vec4f_Set3(0.0f, 0.0f, 0.0f, &p);
    PlaneFromPointNormal(&Timer2_ClipPlanes[1], &n, &p);

    Vec4f_Set3(0.0f, 1.0f, -1.0f, &n);
    Vec4f_Set3(0.0f, 0.0f, 0.0f, &p);
    PlaneFromPointNormal(&Timer2_ClipPlanes[2], &n, &p);

    Vec4f_Set3(0.0f, -1.0f, -1.0f, &n);
    Vec4f_Set3(0.0f, 0.0f, 0.0f, &p);
    PlaneFromPointNormal(&Timer2_ClipPlanes[3], &n, &p);

    Vec4f_Set3(0.0f, 0.0f, 1.0f, &n);
    Vec4f_Set3(0.0f, 0.0f, Timer2_ViewportParams[3], &p);
    PlaneFromPointNormal(&Timer2_ClipPlanes[4], &n, &p);

    Vec4f_Set3(0.0f, 0.0f, -1.0f, &n);
    Vec4f_Set3(0.0f, 0.0f, Timer2_ViewportParams[2], &p);
    PlaneFromPointNormal(&Timer2_ClipPlanes[5], &n, &p);

    RslMatrixSetPerspective(nearZ, farZ, viewWindowX, viewWindowY, &Timer2_ProjectionMatrix);
    Timer2_RenderStateFlags |= 0x800;
    Timer2_MatrixDirtyMask |= 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f57a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_SetRenderRect(const Timer2Vec4* rect, s32 c, f32 a, f32 b) {
    f32 subpixelScale = static_cast<f32>((1 << c) - 1);
    f32 offsetX = (-Timer2_SubpixelOffsetX[Timer2_SubpixelMode] * subpixelScale + subpixelScale) * 0.0625f;
    f32 offsetY = (-Timer2_SubpixelOffsetY[Timer2_SubpixelMode] * subpixelScale + subpixelScale) * 0.0625f;
    Timer2Vec4* savedRect = reinterpret_cast<Timer2Vec4*>(Timer2_SavedRenderRect);
    *savedRect = *rect;
    Timer2_SubpixelBits = c;
    Timer2_RenderRectParams[0] = a;
    Timer2_RenderRectParams[1] = b;
    RslMatrixSetViewport(offsetX, offsetY, a, b, &Timer2_RenderRectMatrix, rect);
    f32 halfW = rect->z * 0.5f;
    f32 cx = a + rect->x + halfW;
    f32 halfH = rect->w * 0.5f;
    f32 cy = b + rect->y + halfH;
    Timer2_RenderRectAdjust.x = halfW / ((cx < 2048.0f) ? cx : (4096.0f - cx));
    Timer2_RenderRectAdjust.y = halfH / ((cy < 2048.0f) ? cy : (4096.0f - cy));
    Timer2_RenderRectAdjust.z = 1.0f;
    Timer2_RenderRectAdjust.w = 1.0f;
    Timer2_EmitScissor(0, rect);
    Timer2_EmitScissor(1, rect);
    Timer2_RenderStateFlags |= 0x1000;
    Timer2_MatrixDirtyMask |= 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5a18);
#endif

void Timer2_SetRenderRectParams(f32 a, f32 b) {
    Timer2_RenderRectParamA = a;
    Timer2_RenderRectParamB = b;
    Timer2_SetRenderRect(reinterpret_cast<Timer2Vec4*>(Timer2_SavedRenderRect), Timer2_SubpixelBits, Timer2_RenderRectParams[0], Timer2_RenderRectParams[1]);
}

void Timer2_SetSubpixelMode(s32 v) {
    if (v != 0) {
        Timer2_SubpixelMode = 1;
    } else {
        Timer2_SubpixelMode = 0;
    }
    Timer2_SetRenderRect(reinterpret_cast<Timer2Vec4*>(Timer2_SavedRenderRect), Timer2_SubpixelBits, Timer2_RenderRectParams[0], Timer2_RenderRectParams[1]);
}
__asm__("nop\n");

#ifdef NON_MATCHING
void Timer2_SetShaderProgram(u8* program) {
    Timer2ShaderProgram* shader = reinterpret_cast<Timer2ShaderProgram*>(program);
    if (program != reinterpret_cast<u8*>(Timer2_ShaderProgram)) {
        Timer2_ShaderProgram = reinterpret_cast<s32>(program);
        Timer2_RenderStateFlags |= 2;
    }
    if (shader->slotId != Timer2_CurrentContext) {
        Timer2_RenderStateFlags |= 5;
        Timer2_CurrentContext = shader->slotId;
        if (Timer2_BlendFlag != 0) {
            Timer2_RenderStateFlags |= 0x2000;
        }
    }
}
#else
extern "C" void Timer2_SetShaderProgram(u8* p) {
    if (p != (u8*)Timer2_ShaderProgram) {
        Timer2_ShaderProgram = (s32)p;
        Timer2_RenderStateFlags |= 2;
    }
    if (*(s32*)(p + 0x50) != Timer2_CurrentContext) {
        Timer2_RenderStateFlags |= 5;
        Timer2_CurrentContext = *(s32*)(p + 0x50);
        if (Timer2_BlendFlag != 0) {
            Timer2_RenderStateFlags |= 0x2000;
        }
    }
}
#endif

#ifdef NON_MATCHING
void Timer2_SetRenderMode(s32 mode) {
    if (mode != Timer2_RenderMode) {
        Timer2_RenderMode = mode;
        Timer2_RenderStateFlags |= 4;
    }
}
#else
extern "C" void Timer2_SetRenderMode(s32 v) {
    if (v != Timer2_RenderMode) {
        Timer2_RenderMode = v;
        Timer2_RenderStateFlags |= 4;
    }
}
#endif

#ifdef NON_MATCHING
void Timer2_SetBlendFlag(s32 flag) {
    if (flag != Timer2_BlendFlag) {
        Timer2_BlendFlag = flag;
        Timer2_RenderStateFlags |= 0x2000;
    }
}
#else
extern "C" void Timer2_SetBlendFlag(s32 v) {
    if (v != Timer2_BlendFlag) {
        Timer2_BlendFlag = v;
        Timer2_RenderStateFlags |= 0x2000;
    }
}
#endif

#ifdef NON_MATCHING
void Timer2_SetAlphaTestEnable(s32 enable) {
    if (enable != 0) {
        if (!(Timer2_CtrlBlock.f34 & 1)) {
            Timer2_CtrlBlock.f34 |= 1;
            Timer2_RenderStateFlags |= 8;
        }
    } else {
        if (Timer2_CtrlBlock.f34 & 1) {
            Timer2_CtrlBlock.f34 &= ~1;
            Timer2_RenderStateFlags |= 8;
        }
    }
}
#else
extern "C" void Timer2_SetAlphaTestEnable(s32 v) {
    if (v != 0) {
        if (!(Timer2_CtrlBlock.f34 & 1)) {
            Timer2_CtrlBlock.f34 |= 1;
            Timer2_RenderStateFlags |= 8;
        }
    } else {
        if (Timer2_CtrlBlock.f34 & 1) {
            Timer2_CtrlBlock.f34 &= ~1;
            Timer2_RenderStateFlags |= 8;
        }
    }
}
#endif

#ifdef NON_MATCHING
void Timer2_SetStateFloat(f32 value) {
    if (Timer2_CtrlBlock.f3c != value) {
        Timer2_RenderStateFlags |= 8;
    }
    Timer2_CtrlBlock.f3c = value;
}
#else
extern "C" void Timer2_SetStateFloat(f32 v) {
    if (Timer2_CtrlBlock.f3c != v)
        Timer2_RenderStateFlags |= 8;
    Timer2_CtrlBlock.f3c = v;
}
#endif

#ifdef NON_MATCHING
void Timer2_SetStateMode(s32 enable) {
    if (static_cast<s32>(Timer2_IsStateClear()) != enable) {
        if (enable != 0) {
            Timer2_RegBlock.f00 = (reinterpret_cast<u32>(Timer2_VU1Code_StateOn) - reinterpret_cast<u32>(Timer2_VU1CodeBase)) >> 3;
        } else {
            Timer2_RegBlock.f00 = (reinterpret_cast<u32>(Timer2_VU1Code_StateOff) - reinterpret_cast<u32>(Timer2_VU1CodeBase)) >> 3;
        }
        Timer2_RenderStateFlags |= 8;
    }
}
#else
extern "C" void Timer2_SetStateMode(s32 v) {
    if ((s32)Timer2_IsStateClear() != v) {
        if (v != 0) {
            Timer2_RegBlock.f00 = ((u32)Timer2_VU1Code_StateOn - (u32)Timer2_VU1CodeBase) >> 3;
        } else {
            Timer2_RegBlock.f00 = ((u32)Timer2_VU1Code_StateOff - (u32)Timer2_VU1CodeBase) >> 3;
        }
        Timer2_RenderStateFlags |= 8;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
void Timer2_SetBackgroundColor(u32 v) {
    if (Timer2_BackgroundColor != v) {
        Timer2_CtrlBlock.f2c = v >> 24;
        Timer2_BackgroundColor = v;
        Timer2_RenderStateFlags |= 8;
        Timer2_CtrlBlock.f20 = v & 0xFF;
        Timer2_CtrlBlock.f24 = (v >> 8) & 0xFF;
        Timer2_CtrlBlock.f28 = (v >> 16) & 0xFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5ea0);
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F5F00);

#ifdef NON_MATCHING
void Timer2_SetStateFlag2(s32 idx, s32 enable) {
    if (Timer2_DisableStateFlag2 != 0) {
        enable = 0;
    }
    if (enable != 0) {
        if (!(Timer2_CtrlBlock.f34 & 2)) {
            Timer2_CtrlBlock.f34 |= 2;
            Timer2_RenderStateFlags |= 8;
            Timer2_SetGifTagFlag(idx, 0x20, 1);
        }
    } else {
        if (Timer2_CtrlBlock.f34 & 2) {
            Timer2_CtrlBlock.f34 &= ~2;
            Timer2_RenderStateFlags |= 8;
            Timer2_SetGifTagFlag(idx, 0x20, 0);
        }
    }
}
#else
extern "C" void Timer2_SetStateFlag2(s32 a, s32 b) {
    if (Timer2_DisableStateFlag2 != 0) {
        b = 0;
    }
    if (b != 0) {
        if (!(Timer2_CtrlBlock.f34 & 2)) {
            Timer2_CtrlBlock.f34 |= 2;
            Timer2_RenderStateFlags |= 8;
            Timer2_SetGifTagFlag(a, 0x20, 1);
        }
    } else {
        if (Timer2_CtrlBlock.f34 & 2) {
            Timer2_CtrlBlock.f34 &= ~2;
            Timer2_RenderStateFlags |= 8;
            Timer2_SetGifTagFlag(a, 0x20, 0);
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void Timer2_SetFogColor(u32 color) {
    u32 idx = GsRegQueueCount;
    u64 val = ((color & 0xFF) << 16) | (color & 0xFF00) | ((color >> 16) & 0xFF);
    Timer2_GsRegQueue[idx].reg = 0x3D;
    Timer2_GsRegQueue[idx].val = val;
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
    if (f4c != Timer2_CtrlBlock.f4c || f48 != Timer2_CtrlBlock.f48) {
        Timer2_CtrlBlock.f48 = f48;
        Timer2_RenderStateFlags |= 8;
        Timer2_CtrlBlock.f4c = f4c;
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
    Timer2_GsRegQueue[i].reg = (idx == 0) ? 0x40 : 0x41;
    Timer2_GsRegQueue[i].val = val;
    GsRegQueueCount = i + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6088);
#endif

#ifdef NON_MATCHING
bool Timer2_IsStateClear(void) {
    const u32 expected = (reinterpret_cast<u32 >(Timer2_VU1Code_StateOn) - reinterpret_cast<u32 >(Timer2_VU1CodeBase)) >> 3;
    return (Timer2_RegBlock.f00 ^ expected) == 0;
}
#else
bool Timer2_IsStateClear(void) {
    return (Timer2_RegBlock.f00 ^ (((u32)Timer2_VU1Code_StateOn - (u32)Timer2_VU1CodeBase) >> 3)) == 0;
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void Timer2_UpdateGifTag(s32 idx, u32 val) {
    Timer2RegEntry& entry = Timer2_CtrlBlock.regs[idx];
    const u64 oldTag = entry.f00;
    if (idx == 0) {
        val &= ~0x200U;
    } else {
        val |= 0x200U;
    }
    const u64 newTag = (oldTag & 0xFE00FFFFFFFF7FFFULL) | (static_cast<u64>(val) << 47);
    entry.f00 = newTag;
    if (oldTag != newTag) {
        Timer2_RenderStateFlags |= 8;
    }
    entry.f0c = (entry.f08 & 0xFFFC7FFF) | 0x28000;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f61c0);
#endif

void Timer2_SetGifTagFlag(s32 idx, u32 mask, s32 enable) {
    u32 val = (u32)(Timer2_CtrlBlock.regs[idx].f00 >> 47);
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
    if (key == Timer2_TextureCacheKeys[idx]) {
        return;
    }
    Timer2_TextureCacheKeys[idx] = key;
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
    if (Timer2_UseSecondaryUpload == 0) {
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
    u32 tbp = Timer2_TextureBases[idx].f00;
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
        if (Timer2_UseSecondaryUpload == 0) {
            BuildTextureUploadPacketPrimary(pkt0, uploadPsm, uploadW, uploadH, bytes, mipData, tbp);
        } else {
            BuildTextureUploadPacketSecondary(pkt1, uploadPsm, uploadW, uploadH, bytes, mipData, tbp);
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
               static_cast<u64>(Timer2_TextureBases[idx].f00 >> 6);
    if (tcc != 0) {
        tex0 |= 0x400000000ULL;
    }
    Timer2FlagPair dirtyFlags = Timer2_TexDirtyFlags;
    Timer2_TexRegisters[idx] = (Timer2_TexRegisters[idx] & 0xFFFFFFF800000000ULL) | tex0;
    Timer2_RenderStateFlags |= dirtyFlags.f[idx];
    TextureUploadCache_Commit(idx, mipCount);
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f62b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_SetTex0(s32 idx, u32 psm, u32 tbw, u32 tw, u32 th, s32 tcc, u32 tbp) {
    Timer2_TextureCacheKeys[idx] = 0;
    u64 tex0 = (static_cast<u64>(th) << 30) |
               (static_cast<u64>(tw) << 26) |
               (static_cast<u64>(psm) << 20) |
               (static_cast<u64>(tbw) << 14) |
               static_cast<u64>(tbp >> 6);
    if (tcc != 0) {
        tex0 |= 0x400000000ULL;
    }
    Timer2FlagPair flags = Timer2_TexDirtyFlags;
    Timer2_TexRegisters[idx] = (Timer2_TexRegisters[idx] & 0xFFFFFFF800000000ULL) | tex0;
    TextureUploadCache_Commit(idx, 1);
    Timer2_RenderStateFlags |= flags.f[idx];
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6968);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_UploadClut(s32 idx, u8* clutData, u32 psm, u32 entries, s32 flush) {
    Timer2FlagPair flags = Timer2_TexDirtyFlags;
    if (clutData == Timer2_ClutData[idx]) {
        return;
    }
    Timer2_ClutData[idx] = clutData;
    if (clutData == NULL) {
        return;
    }
    u64* pkt0 = NULL;
    u64* pkt1 = NULL;
    if (Timer2_UseSecondaryUpload == 0) {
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

    if (Timer2_UseSecondaryUpload == 0) {
        if (entries == 0x100) {
            BuildTextureUploadPacketPrimary(pkt0, psm, 4, 4, bpp << 5, clutData, Timer2_ClutBases[idx].f00);
        } else {
            BuildTextureUploadPacketPrimary(pkt0, psm, 3, 1, bpp << 1, clutData, Timer2_ClutBases[idx].f00);
        }
    } else {
        if (entries == 0x100) {
            BuildTextureUploadPacketSecondary(pkt1, psm, 4, 4, bpp << 5, clutData, Timer2_ClutBases[idx].f00);
        } else {
            BuildTextureUploadPacketSecondary(pkt1, psm, 3, 1, bpp << 1, clutData, Timer2_ClutBases[idx].f00);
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

    Timer2_TexRegisters[idx] = (Timer2_TexRegisters[idx] & 0x1FFFFFFFFFULL) |
                      (static_cast<u64>(Timer2_ClutBases[idx].f00 >> 6) << 37) |
                      (static_cast<u64>(psm) << 51) |
                      0x2000000000000000ULL;
    Timer2_RenderStateFlags |= flags.f[idx];
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6a78);
#endif

#ifdef NON_MATCHING
u64 Timer2_GetTexRegister(s32 idx) {
    return Timer2_TexRegisters[idx];
}
#else
u64 Timer2_GetTexRegister(s32 idx) {
    return Timer2_TexRegisters[idx];
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (64-bit mask synthesis diff only)
void Timer2_SetTextureFunction(s32 idx, u32 val) {
    Timer2FlagPair flags = Timer2_TexDirtyFlags;
    const u64 oldValue = Timer2_TexRegisters[idx];
    const u64 shifted = static_cast<u64>(val) << 35;
    const u64 fieldMask = 0x1800000000ULL;
    if ((oldValue & fieldMask) != shifted) {
        Timer2_TexRegisters[idx] = (oldValue & ~fieldMask) | shifted;
        Timer2_RenderStateFlags |= flags.f[idx];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6de0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
void Timer2_SetTextureMinFilter(s32 idx, u32 val) {
    const u64 oldValue = Timer2_TexLodRegisters[idx];
    const u32 shifted = val << 6;
    Timer2FlagPair flags = Timer2_TexFilterDirtyFlags;
    const u64 fieldMask = 0x1C0ULL;
    if (static_cast<u32>(oldValue & fieldMask) != shifted) {
        Timer2_TexLodRegisters[idx] = (oldValue & ~fieldMask) | static_cast<u64>(shifted);
        Timer2_RenderStateFlags |= flags.f[idx];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6e68);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
void Timer2_SetTextureMagFilter(s32 idx, u32 val) {
    const u64 oldValue = Timer2_TexLodRegisters[idx];
    const u32 magFilter = val << 5;
    Timer2FlagPair flags = Timer2_TexFilterDirtyFlags;
    if (static_cast<u32>(oldValue & 0x20) != magFilter) {
        Timer2_TexLodRegisters[idx] = (oldValue & ~0x20ULL) | magFilter;
        Timer2_RenderStateFlags |= flags.f[idx];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6ee0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_SetTextureLod(s32 idx, u32 lodClamp, u32 lodBias, u32 lcm) {
    const u64 oldValue = Timer2_TexLodRegisters[idx];
    const u64 newFields = (static_cast<u64>(lodBias) << 32) |
                          (static_cast<u64>(lodClamp) << 19) |
                          static_cast<u64>(lcm);
    const u64 fieldMask = 0x00000FFF00180001ULL;
    Timer2FlagPair flags = Timer2_TexFilterDirtyFlags;
    if ((oldValue & fieldMask) != newFields) {
        Timer2_RenderStateFlags |= flags.f[idx];
        Timer2_TexLodRegisters[idx] = (oldValue & ~fieldMask) | newFields;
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

    return static_cast<f32>(exponent) + Vec4fDotProduct(poly, Timer2_Log2PolyCoeffs);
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

    const u32 vuAddr = (reinterpret_cast<u32>(Timer2_VU1Data_TexMatrix) - reinterpret_cast<u32>(Timer2_VU1DataBase)) >> 4;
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
    Timer2GsRegTable regs = Timer2_FrameBufferRegs;
    Timer2Vec4 rect;
    rect.x = 0.0f;
    rect.y = 0.0f;
    rect.z = static_cast<f32>(fbw);
    rect.w = static_cast<f32>(fbh);
    u32 i = GsRegQueueCount;
    Timer2_GsRegQueue[i].reg = regs.reg[idx];
    Timer2_GsRegQueue[i].val = (static_cast<u64>(fbmsk) << 32) |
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
    Timer2GsRegTable regs = Timer2_ZBufferRegs;
    u32 i = GsRegQueueCount;
    Timer2_GsRegQueue[i].reg = regs.reg[idx];
    Timer2_GsRegQueue[i].val = (static_cast<u64>(static_cast<u32>(zmsk)) << 32) |
                        (static_cast<u64>(psm & 0xF) << 24) |
                        static_cast<u64>(zbp >> 11);
    GsRegQueueCount = i + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f72c8);
#endif

#ifdef NON_MATCHING
void Timer2_ResetCounters(void) {
    Timer2_TextureCacheKeys[0] = 0;
    Timer2_TextureCacheKeys[1] = 0;
    Timer2_ClutData[0] = 0;
    Timer2_ClutData[1] = 0;
}
#else
void Timer2_ResetCounters(void) {
    Timer2_TextureCacheKeys[0] = 0;
    Timer2_TextureCacheKeys[1] = 0;
    Timer2_ClutData[0] = 0;
    Timer2_ClutData[1] = 0;
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
void Timer2_SetRenderFlagDirty(void) {
    Timer2_RenderStateFlags |= 0x10;
}

void Timer2_SetRenderState(u32 flags) {
    Timer2_ClearRenderFlags(flags);
    Timer2_FlushRenderState();
    Timer2_RenderStateFlags = flags;
}
#else
extern "C" {
void Timer2_SetRenderFlagDirty(void);
void Timer2_SetRenderState(u32 v);
}
void Timer2_SetRenderFlagDirty(void) {
    Timer2_RenderStateFlags |= 0x10;
}
__asm__("nop\n");

void Timer2_SetRenderState(u32 v) {
    Timer2_ClearRenderFlags(v);
    Timer2_FlushRenderState();
    Timer2_RenderStateFlags = v;
}
__asm__("nop\n");
#endif

void Timer2_ClearRenderFlags(u32 mask) {
    Timer2_RenderStateFlags &= ~mask;
}

#ifdef NON_MATCHING
void Timer2_ResetCallbackState(void) {
    DestroyCallbackNode(Timer2_VUState);
    ResetCallbackNode(Timer2_VUState);
    Timer2_MatrixDirtyMask = 7;
}
#else
extern "C" void Timer2_ResetCallbackState(void);
void Timer2_ResetCallbackState(void) {
    DestroyCallbackNode(Timer2_VUState);
    ResetCallbackNode(Timer2_VUState);
    Timer2_MatrixDirtyMask = 7;
}
__asm__("nop\n");
#endif

#ifdef NON_MATCHING
void Timer2_Nop(void) __asm__("FUN_002f7418");
void Timer2_Nop(void) {
}

s32 Timer2_GetLastVisibility(void) __asm__("FUN_002f7420");
s32 Timer2_GetLastVisibility(void) {
    return Timer2_LastVisibility;
}
#else
extern "C" {
void Timer2_Nop(void) {
}
}

s32 Timer2_GetLastVisibility(void) {
    return Timer2_LastVisibility;
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 Timer2_TestSphereVisibility(const void* shape, s32 flag) {
    s32 out0;
    s32 out1;
    VU1_SetCullProgram(0xDC);
    if (Timer2_MatrixDirtyMask != 0) {
        Timer2_UpdateMatrices();
    }
    u32 target = (flag == 0) ? (u32)Timer2_VU1Data_SphereTest0 : (u32)Timer2_VU1Data_SphereTest1;
    u32 offset = ((target - Timer2_VUState->f0c) >> 3) + Timer2_VUState->f08;
    VU1_TestSphere(offset, shape, &out0, &out1);
    out1 &= 0xFFF;
    out0 &= 0xFFF;
    if ((out1 & 0x3F) != 0x3F) {
        if ((out0 & 0x3F) != 0) {
            Timer2_LastVisibility = 0;
            return 0;
        }
        if ((out1 & 0xFC0) != 0xFC0) {
            Timer2_LastVisibility = 2;
            return 2;
        }
    }
    Timer2_LastVisibility = 1;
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
    VU1_SetCullProgram(0xDC);
    if (Timer2_MatrixDirtyMask != 0) {
        Timer2_UpdateMatrices();
    }
    u32 target = (flag == 0) ? (u32)Timer2_VU1Data_BoxTest0 : (u32)Timer2_VU1Data_BoxTest1;
    u32 offset = ((target - Timer2_VUState->f0c) >> 3) + Timer2_VUState->f08;
    VU1_TestBox(offset, box, &out0, &out1);
    out1 &= 0xFFF;
    out0 &= 0xFFF;
    if ((out1 & 0x3F) != 0x3F) {
        if ((out0 & 0x3F) != 0x3F) {
            Timer2_LastVisibility = 0;
            return 0;
        }
        if ((out1 & 0xFC0) != 0xFC0) {
            Timer2_LastVisibility = 2;
            return 2;
        }
    }
    Timer2_LastVisibility = 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7528);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_UpdateMatrices(void) {
    if (Timer2_MatrixDirtyMask & 1) {
        Timer2Vec4 vec;
        f32 viewX = Timer2_ViewportParams[0];
        f32 aspect = viewX / Timer2_ViewportParams[1];
        f32 guardX = viewX / Timer2_RenderRectAdjust.x;
        f32 guardY = aspect / Timer2_RenderRectAdjust.y;

        vec.x = 1.0f;
        vec.y = -viewX;
        vec.z = 0.0f;
        vec.w = 0.0f;
        Vec4fNormalise(&vec);
        Timer2_CullingMatrices[2].right.z = -vec.x;
        Timer2_CullingMatrices[2].right.pad = vec.x;
        Timer2_CullingMatrices[2].up.z = 0.0f;
        Timer2_CullingMatrices[2].up.pad = 0.0f;
        Timer2_CullingMatrices[2].at.z = vec.y;
        Timer2_CullingMatrices[2].at.pad = vec.y;
        Timer2_CullingMatrices[2].pos.z = 0.0f;
        Timer2_CullingMatrices[2].pos.pad = 0.0f;

        vec.x = 1.0f;
        vec.y = -aspect;
        Vec4fNormalise(&vec);
        Timer2_CullingMatrices[2].right.x = 0.0f;
        Timer2_CullingMatrices[2].right.y = 0.0f;
        Timer2_CullingMatrices[2].up.x = -vec.x;
        Timer2_CullingMatrices[2].up.y = vec.x;
        Timer2_CullingMatrices[2].at.x = vec.y;
        Timer2_CullingMatrices[2].at.y = vec.y;
        Timer2_CullingMatrices[2].pos.x = 0.0f;
        Timer2_CullingMatrices[2].pos.y = 0.0f;

        Timer2_CullingMatrices[1].right.z = 0.0f;
        Timer2_CullingMatrices[1].right.pad = 0.0f;
        Timer2_CullingMatrices[1].up.z = 0.0f;
        Timer2_CullingMatrices[1].up.pad = 0.0f;
        Timer2_CullingMatrices[1].at.z = -1.0f;
        Timer2_CullingMatrices[1].at.pad = 1.0f;
        Timer2_CullingMatrices[1].pos.z = Timer2_ViewportParams[2];
        Timer2_CullingMatrices[1].pos.pad = -Timer2_ViewportParams[3];

        vec.x = 1.0f;
        vec.y = -guardX;
        Vec4fNormalise(&vec);
        Timer2_CullingMatrices[1].right.x = -vec.x;
        Timer2_CullingMatrices[1].right.y = vec.x;
        Timer2_CullingMatrices[1].up.x = 0.0f;
        Timer2_CullingMatrices[1].up.y = 0.0f;
        Timer2_CullingMatrices[1].at.x = vec.y;
        Timer2_CullingMatrices[1].at.y = vec.y;
        Timer2_CullingMatrices[1].pos.x = 0.0f;
        Timer2_CullingMatrices[1].pos.y = 0.0f;

        vec.x = 1.0f;
        vec.y = -guardY;
        Vec4fNormalise(&vec);
        Timer2_CullingMatrices[0].right.x = 0.0f;
        Timer2_CullingMatrices[0].right.y = 0.0f;
        Timer2_CullingMatrices[0].right.z = 0.0f;
        Timer2_CullingMatrices[0].right.pad = 0.0f;
        Timer2_CullingMatrices[0].up.x = 0.0f;
        Timer2_CullingMatrices[0].up.y = 0.0f;
        Timer2_CullingMatrices[0].up.z = -vec.x;
        Timer2_CullingMatrices[0].up.pad = vec.x;
        Timer2_CullingMatrices[0].at.x = -1.0f;
        Timer2_CullingMatrices[0].at.y = 1.0f;
        Timer2_CullingMatrices[0].at.z = vec.y;
        Timer2_CullingMatrices[0].at.pad = vec.y;
        Timer2_CullingMatrices[0].pos.x = Timer2_ViewportParams[2];
        Timer2_CullingMatrices[0].pos.y = -Timer2_ViewportParams[3];
        Timer2_CullingMatrices[0].pos.z = 0.0f;
        Timer2_CullingMatrices[0].pos.pad = 0.0f;

        u32 offset = (((u32)Timer2_VU1Data_CullingMatrices - Timer2_VUState->f0c) >> 3) + Timer2_VUState->f08;
        VU1_UploadMatrixBlock(offset, Timer2_CullingMatrices);
        Timer2_MatrixDirtyMask |= 6;
    }
    if (Timer2_MatrixDirtyMask & 2) {
        u32 offset = (((u32)Timer2_VU1Data_CameraMatrix - Timer2_VUState->f0c) >> 3) + Timer2_VUState->f08;
        VU1_UploadMatrixPair(offset, Timer2_CameraViewMatrixData);
        Timer2_MatrixDirtyMask |= 4;
    }
    if (Timer2_MatrixDirtyMask & 4) {
        u32 offset = (((u32)Timer2_VU1Data_InstanceMatrix - Timer2_VUState->f0c) >> 3) + Timer2_VUState->f08;
        VU1_UploadMatrixPair(offset, Timer2_InstanceMatrixData);
    }
    Timer2_MatrixDirtyMask = 0;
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
            pkt[4 + i * 2] = Timer2_GsRegQueue[i].val;
            pkt[5 + i * 2] = Timer2_GsRegQueue[i].reg;
        }
        GsRegQueueCount = 0;
    }
}

static inline void FlushTexGsRegs(void) {
    if ((Timer2_RenderStateFlags & 0x80) != 0) {
        u64 val = Timer2_TexRegisters[0];
        u32 idx = GsRegQueueCount;
        Timer2_GsRegQueue[idx].reg = 6;
        Timer2_GsRegQueue[idx].val = val;
        GsRegQueueCount = idx + 1;
    }
    if ((Timer2_RenderStateFlags & 0x100) != 0) {
        u64 val = Timer2_TexRegisters[1];
        u32 idx = GsRegQueueCount;
        Timer2_GsRegQueue[idx].reg = 7;
        Timer2_GsRegQueue[idx].val = val;
        GsRegQueueCount = idx + 1;
    }
    if ((Timer2_RenderStateFlags & 0x20) != 0) {
        u64 val = Timer2_TexLodRegisters[0];
        u32 idx = GsRegQueueCount;
        Timer2_GsRegQueue[idx].reg = 0x14;
        Timer2_GsRegQueue[idx].val = val;
        GsRegQueueCount = idx + 1;
    }
    if ((Timer2_RenderStateFlags & 0x40) != 0) {
        u64 val = Timer2_TexLodRegisters[1];
        u32 idx = GsRegQueueCount;
        Timer2_GsRegQueue[idx].reg = 0x15;
        Timer2_GsRegQueue[idx].val = val;
        GsRegQueueCount = idx + 1;
    }
    Timer2_RenderStateFlags &= ~0x1E0;
    FlushGsRegQueue();
}

// Logic-verified against SLUS_215.90
extern "C" void Timer2_FlushTexGsRegs(void) {
    FlushTexGsRegs();
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7908);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_FlushTexGsRegsAlt(void) {
    FlushTexGsRegs();
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7b30);
#endif

#ifdef NON_MATCHING
static inline void FlushGsRegs(void) {
    Timer2_FlushRenderState();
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
void Timer2_DrawModelPacket(void* packet) {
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
    Timer2_EnableFlagState = 1;
    Timer2_RenderStateFlags |= 4;
}
#else
void Timer2_EnableFlag(void) {
    Timer2_EnableFlagState = 1;
    Timer2_RenderStateFlags |= 4;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_ResetDmaCallState(void) {
    Timer2_EnableFlagState = 0;
    Timer2_PendingDmaCall = 0;
    Timer2_RenderStateFlags |= 4;
}

void Timer2_SetPendingDmaCall(s32 dmaCall) {
    if (Timer2_PendingDmaCall != dmaCall) {
        Timer2_RenderStateFlags |= 0x80000000;
        Timer2_PendingDmaCall = dmaCall;
    }
}
#else
void Timer2_ResetDmaCallState(void) {
    Timer2_EnableFlagState = 0;
    Timer2_PendingDmaCall = 0;
    Timer2_RenderStateFlags |= 4;
}
__asm__("nop\n");

void Timer2_SetPendingDmaCall(s32 v) {
    if (Timer2_PendingDmaCall != v) {
        Timer2_RenderStateFlags |= 0x80000000;
        Timer2_PendingDmaCall = v;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_DrawModelPacketVariant(void* packet) {
    FlushGsRegs();
    if ((s32)Timer2_RenderStateFlags < 0) {
        EmitDmaCall((u32)Timer2_PendingDmaCall);
        Timer2_RenderStateFlags &= 0x7FFFFFFF;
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
    Timer2_FlushRenderState();
    FlushGsRegQueue();

    Timer2RenderContext* ctx = reinterpret_cast<Timer2RenderContext*>(Timer2_CurrentContext);
    Timer2SlotLayout slotLayout;
    Timer2_BuildSlotLayout(&slotLayout, ctx->slotInfo, mask, 0);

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
    Vec4f_Set4(0.0f, 0.0f, 0.0f, 0.0f, &zeroVec);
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
    return ((u32)sym - (u32)Timer2_VU1CodeBase) >> 3;
}

static inline u32 VuDataOffset(const u8* sym) {
    return ((u32)sym - (u32)Timer2_VU1DataBase) >> 4;
}

static inline void QueueGsReg(u64 val, u64 reg) {
    u32 idx = GsRegQueueCount;
    Timer2_GsRegQueue[idx].val = val;
    Timer2_GsRegQueue[idx].reg = reg;
    GsRegQueueCount = idx + 1;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void Timer2_FlushRenderState(void) {
    if ((Timer2_RenderStateFlags & 0x1) != 0) {
        Timer2RenderContext* context = reinterpret_cast<Timer2RenderContext*>(Timer2_CurrentContext);
        EmitDmaCallFlushe(reinterpret_cast<u32>(context->packet));
        Timer2PluginNode* listEnd = &context->pluginList;
        for (Timer2PluginNode* node = listEnd->next; node != listEnd; node = node->next) {
            if (node->onContextChange != NULL) {
                node->onContextChange(context, node->arg1, node->arg2);
            }
        }
    }

    if ((Timer2_RenderStateFlags & 0x2) != 0) {
        EmitDmaCallFlushe(static_cast<u32>(Timer2_ShaderProgram));
    }

    if ((Timer2_RenderStateFlags & 0x4) != 0) {
        struct SlotHeader {
            u64 q[6];
        };

        Timer2RenderContext* context = reinterpret_cast<Timer2RenderContext*>(Timer2_CurrentContext);
        Timer2SlotLayout slotLayout;
        Timer2_BuildSlotLayout(&slotLayout, context->slotInfo, Timer2_RenderMode, Timer2_EnableFlagState);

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

    if ((Timer2_RenderStateFlags & 0x1) != 0) {
        Timer2RenderContext* context = reinterpret_cast<Timer2RenderContext*>(Timer2_CurrentContext);
        Timer2PluginNode* listEnd = &context->pluginList;
        for (Timer2PluginNode* node = listEnd->next; node != listEnd; node = node->next) {
            if (node->onPluginInit != NULL) {
                node->onPluginInit(node->vuAddr, node->arg1, node->arg2);
            }
        }
    } else if ((Timer2_RenderStateFlags & 0x10) != 0) {
        Timer2RenderContext* context = reinterpret_cast<Timer2RenderContext*>(Timer2_CurrentContext);
        Timer2PluginNode* listEnd = &context->pluginList;
        for (Timer2PluginNode* node = listEnd->next; node != listEnd; node = node->next) {
            if (node->onPluginUpdate != NULL) {
                node->onPluginUpdate(node->vuAddr, node->arg1, node->arg2);
            }
        }
    }

    if ((Timer2_RenderStateFlags & 0x11) != 0 && (Timer2_RenderStateFlags & 0x600) != 0x600) {
        u32 viewCode = 0;
        u32 instanceCode = 0;
        if ((Timer2_RenderStateFlags & 0x400) == 0) {
            viewCode = 0x14000000U | VuCodeOffset(Timer2_VU1Code_View);
        }
        if ((Timer2_RenderStateFlags & 0x200) == 0) {
            instanceCode = 0x14000000U | VuCodeOffset(Timer2_VU1Code_InstanceAlt);
        }
        u64* p = GsBuffer.GetPacketCursor();
        *p++ = 0x10000000ULL;
        GsBuffer.SetPacketCursor(p);
        *p++ = (static_cast<u64>(instanceCode) << 32) | static_cast<u64>(viewCode);
        GsBuffer.SetPacketCursor(p);
    }

    if ((Timer2_RenderStateFlags & 0x2000) != 0) {
        u32* const* entry = reinterpret_cast<u32* const*>(Timer2_ProgramCallbackSets[Timer2_BlendFlag]);
        u64* p = GsBuffer.GetPacketCursor();
        p[0] = (static_cast<u64>(*entry[0]) << 32) | 0x50000000ULL;
        p[1] = 0x10000000ULL;
        p[2] = (static_cast<u64>(*entry[1]) << 32) | 0x50000000ULL;
        p[3] = 0;
        p[4] = (static_cast<u64>(*entry[2]) << 32) | 0x50000000ULL;
        p[5] = 0;
        GsBuffer.SetPacketCursor(p + 6);
    }

    if ((Timer2_RenderStateFlags & 0x8) != 0) {
        u64* p = GsBuffer.GetPacketCursor();
        *p++ = 0x10000005ULL;
        GsBuffer.SetPacketCursor(p);
        *p++ = (static_cast<u64>(0x6C050000U | VuDataOffset(Timer2_VU1Data_Ctrl)) << 32) | 0x10000000ULL;
        GsBuffer.SetPacketCursor(p);

        Timer2CtrlBlock* dst = NULL;
        if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x50) {
            GsBuffer.AdvancePacketCursor(0x50);
            dst = reinterpret_cast<Timer2CtrlBlock*>(p);
        }
        *dst = Timer2_CtrlBlock;
    }

    if ((Timer2_RenderStateFlags & 0x1000) != 0) {
        u64* p = GsBuffer.GetPacketCursor();
        p[0] = 0x10000000ULL;
        p[1] = 0x10000000ULL;
        p[2] = 0x10000005ULL;
        p[3] = (static_cast<u64>(0x6C040000U | VuDataOffset(Timer2_VU1Data_RenderRect)) << 32) | 0x01000101ULL;
        *reinterpret_cast<CMatrix*>(p + 4) = Timer2_RenderRectMatrix;
        p[12] = static_cast<u64>(0x14000000U | VuCodeOffset(Timer2_VU1Code_RenderRect));
        p[13] = 0;
        p[14] = 0x10000001ULL;
        p[15] = (static_cast<u64>(0x6C010000U | VuDataOffset(Timer2_VU1Data_RenderRectExtra)) << 32) | 0x10000000ULL;
        *reinterpret_cast<Timer2Vec4*>(p + 16) = Timer2_RenderRectAdjust;
        GsBuffer.SetPacketCursor(p + 18);
    }

    if ((Timer2_RenderStateFlags & 0x800) != 0) {
        u64* p = GsBuffer.GetPacketCursor();
        p[0] = 0x10000000ULL;
        p[1] = 0x10000000ULL;
        p[2] = 0x10000005ULL;
        p[3] = (static_cast<u64>(0x6C040000U | VuDataOffset(Timer2_VU1Data_Projection)) << 32) | 0x01000101ULL;
        *reinterpret_cast<CMatrix*>(p + 4) = Timer2_ProjectionMatrix;
        p[12] = static_cast<u64>(0x14000000U | VuCodeOffset(Timer2_VU1Code_RenderRect));
        p[13] = 0;
        p[14] = 0x10000006ULL;
        p[15] = static_cast<u64>(0x6C060000U | VuDataOffset(Timer2_VU1Data_ProjectionExtra)) << 32;
        GsBuffer.SetPacketCursor(p + 16);

        Timer2Vec4* dst = NULL;
        if (GsBuffer_GetFreeSpace(&GsBuffer) >= 0x60) {
            GsBuffer.AdvancePacketCursor(0x60);
            dst = reinterpret_cast<Timer2Vec4*>(p + 16);
        }
        for (u32 i = 0; i < 6; i++) {
            dst[i] = Timer2_ClipPlanes[i];
        }
    }

    if ((Timer2_RenderStateFlags & 0x400) != 0) {
        u64* p = GsBuffer.GetPacketCursor();
        p[0] = 0x10000001ULL;
        p[1] = (static_cast<u64>(0x6C010000U | VuDataOffset(Timer2_VU1Data_ViewVector)) << 32) | 0x10000000ULL;
        *reinterpret_cast<Timer2Vec4*>(p + 2) = Timer2_ProjectionData;
        p[4] = 0x10000000ULL;
        p[5] = 0x10000000ULL;
        p[6] = 0x10000005ULL;
        p[7] = (static_cast<u64>(0x6C040000U | VuDataOffset(Timer2_VU1Data_ViewMatrix)) << 32) | 0x01000101ULL;
        *reinterpret_cast<CMatrix*>(p + 8) = *reinterpret_cast<const CMatrix*>(Timer2_CameraViewMatrixData);
        p[16] = static_cast<u64>(0x14000000U | VuCodeOffset(Timer2_VU1Code_Camera));
        p[17] = 0;
        GsBuffer.SetPacketCursor(p + 18);
    }

    if ((Timer2_RenderStateFlags & 0x200) != 0 && Timer2_EnableFlagState == 0) {
        u64* p = GsBuffer.GetPacketCursor();
        if (Timer2_InstanceMatrixPtr == 0) {
            p[0] = 0x10000005ULL;
            p[1] = 0x6C04800001000101ULL;
            *reinterpret_cast<CMatrix*>(p + 2) = *reinterpret_cast<const CMatrix*>(Timer2_InstanceMatrixData);
            p[10] = static_cast<u64>(0x14000000U | VuCodeOffset(Timer2_VU1Code_Instance));
            p[11] = 0;
            GsBuffer.SetPacketCursor(p + 12);
        } else {
            p[0] = (static_cast<u64>(static_cast<u32>(Timer2_InstanceMatrixPtr)) << 32) | 0x30000004ULL;
            p[1] = 0x6C04800000000000ULL;
            p[2] = 0x10000000ULL;
            p[3] = static_cast<u64>(0x14000000U | VuCodeOffset(Timer2_VU1Code_Instance));
            GsBuffer.SetPacketCursor(p + 4);
        }
    }

    if ((Timer2_RenderStateFlags & 0x80) != 0) {
        QueueGsReg(Timer2_TexRegisters[0], 6);
    }
    if ((Timer2_RenderStateFlags & 0x100) != 0) {
        QueueGsReg(Timer2_TexRegister1, 7);
    }
    if ((Timer2_RenderStateFlags & 0x20) != 0) {
        QueueGsReg(Timer2_TexLodRegisters[0], 0x14);
    }
    if ((Timer2_RenderStateFlags & 0x40) != 0) {
        QueueGsReg(Timer2_TexLodRegister1, 0x15);
    }
    Timer2_RenderStateFlags &= 0x80000000U;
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
    CMatrix_Multiply(&viewProjection, &Timer2_ProjectionMatrix, reinterpret_cast<const CMatrix*>(Timer2_CameraViewMatrixData));
    CMatrix_Multiply(&clipMatrix, &viewProjection, reinterpret_cast<const CMatrix*>(Timer2_InstanceMatrixData));
    CMatrix_Copy(&Timer2_ClipMatrix, &clipMatrix);

    if ((Timer2_RenderStateFlags & 0x80) != 0) {
        QueueGsReg(Timer2_TexRegisters[0], 6);
    }
    if ((Timer2_RenderStateFlags & 0x100) != 0) {
        QueueGsReg(Timer2_TexRegister1, 7);
    }
    if ((Timer2_RenderStateFlags & 0x20) != 0) {
        QueueGsReg(Timer2_TexLodRegisters[0], 0x14);
    }
    if ((Timer2_RenderStateFlags & 0x40) != 0) {
        QueueGsReg(Timer2_TexLodRegister1, 0x15);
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
        CMatrix_TransformVec(&clipPos, &Timer2_ClipMatrix, &clip[i].pos);
        clip[i].pos = clipPos;
        clip[i].outcode = Vec4f_CalcOutcode(&clip[i]);
    }

    u32 mask = 0x3F;
    Timer2Vec4* plane = Timer2_ClipPlanes;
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
void Timer2_NoOp(void) {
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
    outside->outcode = Vec4f_CalcOutcode(outside);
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
        CMatrix_TransformVec(&screenPos, &Timer2_RenderRectMatrix, &vertex->pos);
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
extern "C" void Timer2_QueueEndMarker(void) {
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
    RslMatrixSetPerspective(Timer2_ViewportParams[2], Timer2_ViewportParams[3], Timer2_ViewportParams[0], Timer2_ViewportParams[1], &projection);
    f32 subpixelScale = static_cast<f32>((1 << (Timer2_SubpixelBits & 0x1F)) - 1);
    RslMatrixSetViewport(
        -Timer2_SubpixelOffsetX[Timer2_SubpixelMode] * subpixelScale + subpixelScale,
        -Timer2_SubpixelOffsetY[Timer2_SubpixelMode] * subpixelScale + subpixelScale,
        0.0f,
        0.0f,
        &viewport,
        Timer2_SavedRenderRect);
    CMatrix_Multiply(&viewProjection, &viewport, &projection);
    CMatrix_Multiply(&combined, &viewProjection, reinterpret_cast<const CMatrix*>(Timer2_CameraViewMatrixData));
    CMatrix_Copy(reinterpret_cast<CMatrix*>(Timer2_CombinedMatrixData), &combined);
    CMatrix_Multiply(&combined, &viewport, &projection);
    CMatrix_Copy(&Timer2_ProjectionParams, &combined);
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
void Timer2_EmptyHook(void) {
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
    CMatrix_TransformVec(&projected, Timer2_CombinedMatrixData, &point);
    point = projected;
    *outW = point.w;
    if (point.w <= 0.0f) {
        *outZ = 0.0f;
        *outW = 0.0f;
        *outY = 0.0f;
        *outX = 0.0f;
    } else {
        Vec4f_ScaleInPlace(1.0f / point.w, &point);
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
    f32 numerator = Timer2_ProjectionParams.f28 * depth + Timer2_ProjectionParams.f38;
    f32 denominator = Timer2_ProjectionParams.f2c * depth;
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
    Timer2_TextureBases[0].f00 = static_cast<u32>(tbp);
}
#else
extern "C" void Timer2_SetTextureBase(s32 v) {
    Timer2_TextureBases[0].f00 = (u32)v;
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 Timer2_GetTextureBase(void) {
    return static_cast<s32>(Timer2_TextureBases[0].f00);
}
#else
extern "C" s32 Timer2_GetTextureBase(void) {
    return (s32)Timer2_TextureBases[0].f00;
}
#endif
__asm__("nop\n");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void Timer2_ResetMatrices(s32 reset, s32 tag) {
    if (tag == 0xFFFF && reset != 0) {
        IdentityPtr(Timer2_InstanceMatrixData);
        IdentityPtr(Timer2_CameraViewMatrixData);
        IdentityPtr(&Timer2_ProjectionMatrix);
        IdentityPtr(&Timer2_RenderRectMatrix);
        for (s32 i = 0; i < 6; i++) {
            IdentityU64(&Timer2_ClipPlanes[i]);
        }
        IdentityPtr(Timer2_CombinedMatrixData);
        IdentityPtr(&Timer2_ProjectionParams);
        IdentityPtr(&Timer2_ClipMatrix);
        for (s32 i = 0; i < 3; i++) {
            IdentityPtr(&Timer2_CullingMatrices[i]);
        }
        for (s32 i = 0; i < 3; i++) {
            IdentityPtr(&Timer2_ExtraMatricesA[i]);
        }
        for (s32 i = 0; i < 3; i++) {
            IdentityPtr(&Timer2_ExtraMatricesB[i]);
        }
        IdentityPtr(Timer2_DefaultInstanceMatrixData);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002fa138);
#endif

void Timer2_ResetMatricesDefault(void) {
    Timer2_ResetMatrices(1, 0xFFFF);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (1 hazard nop diff only)
s32 Timer2_GetProgressTier(void) {
    s32 tier = 0;
    if (CStats::IndustrialPassed != 0 || Timer2_IndustrialPassedOverride != 0) {
        tier = 1;
    }
    if (CStats::CommercialPassed != 0 || Timer2_CommercialPassedOverride != 0) {
        tier = 2;
    }
    if (CStats::SuburbanPassed != 0 || Timer2_SuburbanPassedOverride != 0) {
        tier = 3;
    }
    if (CStats::GetPercentageProgress() >= 100.0f || Timer2_ProgressCompleteOverride != 0 || Timer2_AllMissionsCompleteOverride != 0) {
        tier = 4;
    }
    return tier;
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002fa2c0);
#endif
