#include "common.h"
#include "cAudioManager.h"
#include "CInstanceList.h"
#include "CPed.h"
#include "FrontendXtra.h"
#include "CPad.h"
#include "CAutomobile.h"

struct CAnimBlendSelection {
    s32 m_bUsePartialBlend;             // 0x00
    CInstanceNode* m_apNodes[12];       // 0x04
};

struct CRpClumpAnimPlugin {
    u8 m_pad00[4];                      // 0x00..0x03
    void* m_pFrame;                     // 0x04
    u8 m_pad08[0x10];                   // 0x08..0x17
    CAnimBlendClumpData* m_pAnimData;   // 0x18
};

extern "C" {
    void* Automobile2Fn_00473108(void* pool) __asm__("FUN_00473108");
    void Automobile2Fn_004731a8(void* pool, void* ptr) __asm__("FUN_004731a8");
    s32 Automobile2Fn_002a6740(void* mgr, u16 id, void* pos, s32 unk) __asm__("FUN_002a6740");
    void Automobile2Fn_002a66d0(void* mgr, u16 id, void* pos, s32 unk) __asm__("FUN_002a66d0");
    void Automobile2Fn_002fa740(void* mgr, void* obj) __asm__("FUN_002fa740");
    s32 AnimBlendAssociation_UpdateBlend(f32 timeDelta, CAnimBlendAssociation* assoc) __asm__("FUN_00156800");
    u32 Automobile2Fn_0018ec88(void* particle, s32 unk) __asm__("FUN_0018ec88");
    void Automobile2Fn_00401ad8(void* list, void* cb, void* data) __asm__("FUN_00401ad8");
    s32 IsClumpSkinned(void* unk) __asm__("FUN_0019b320");
    void RwFrameUpdateObjects(void* frame) __asm__("FUN_001b4688");
    s32 Automobile2Fn_00281300(s32 col) __asm__("FUN_00281300");
    void Automobile2Fn_00280f98(f32 val, s32 col) __asm__("FUN_00280f98");
    void Automobile2Fn_00473238(f32 x, f32 y, f32 z, f32 w, void* out) __asm__("FUN_00473238");
    s32 Automobile2Fn_002805f0(f32 t, s32 col, f32* pos, void* quat) __asm__("FUN_002805f0");
    f32 Automobile2Fn_00405140(void* q1, void* q2) __asm__("FUN_00405140");
    void Automobile2Fn_004050f0(void* q1, void* q2) __asm__("FUN_004050f0");
    void Automobile2Fn_004050a8(void* q1, void* q2) __asm__("FUN_004050a8");
    void Automobile2Fn_00405010(void* q) __asm__("FUN_00405010");
    void Automobile2Fn_00404d70(void* q, void* mat) __asm__("FUN_00404d70");
    void Automobile2Fn_00280c80(f32 t, s32 col, f32* out) __asm__("FUN_00280c80");
    void Automobile2Fn_00280e68(f32 t, s32 col, f32* out) __asm__("FUN_00280e68");
    s32 Automobile2Fn_00178690(void) __asm__("FUN_00178690");
    void Automobile2Fn_0018e610(void* p, s32 flags) __asm__("FUN_0018e610");
    void GaragesNode_Init(void* self) __asm__("FUN_00410380");
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    void StlPoolFree(void* ptr) __asm__("FUN_0046fcf0");
    void* StlPoolAlloc(u32 size) __asm__("FUN_0046fc98");
    void* AllocMemory(u32 size) __asm__("FUN_002bd148");
    void GaragesNode_Destroy(void* self, s32 flags) __asm__("FUN_00410448");
    void Rect_Set(f32 x1, f32 y1, f32 x2, f32 y2, void* out) __asm__("FUN_0017a818");
    void Automobile2Fn_00411d88(void* self) __asm__("FUN_00411d88");
    s32 CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    s32 Automobile2Fn_003b62d8(s32 unk) __asm__("FUN_003b62d8");
    void* Font_GetColor(void) __asm__("FUN_003f4040");
    void Font_PrintStringInternal(void* text, s32 x, s32 y, void* color, void* rect, s32 unk) __asm__("FUN_003f3d88");
    s32 Automobile2Fn_00410ab0(void* self, void* node) __asm__("FUN_00410ab0");
    void Automobile2Fn_003e29f8(FXString* str, s32 id, s32 unk) __asm__("FUN_003e29f8");
    void* Automobile2Fn_00387ad0(void* node, const char* str) __asm__("FUN_00387ad0");
    const char* Automobile2Fn_00387e40(void* node, const char* str) __asm__("FUN_00387e40");
    void InitFXString(FXString* out, const char* str, void* buf) __asm__("FUN_00471070");
    s32 Automobile2Fn_003e2780(FXString* str) __asm__("FUN_003e2780");
    s32 Automobile2Fn_004605d0(const char* str) __asm__("FUN_004605d0");
    f32 Automobile2Fn_004453a8(s32 str) __asm__("FUN_004453a8");
    s32 ParseIntStr(const char* str) __asm__("FUN_004605f0");
    f32 Font_GetHeight(void) __asm__("FUN_003f4138");
    s32 Automobile2Fn_0028b2c0(s32 unk) __asm__("FUN_0028b2c0");
    void Automobile2Fn_003af9b8(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void* out) __asm__("FUN_003af9b8");
    void Automobile2Fn_003aff20(void* out) __asm__("FUN_003aff20");
    void Automobile2Fn_003afbe0(void* out, u32 h) __asm__("FUN_003afbe0");
    s32 Font_GetStringWidth(void* text, s32 x, s32 y, void* rect, s32 unk) __asm__("FUN_003f4280");
    s32 MemMoveBytes(void* dst, void* src, s32 size) __asm__("FUN_0045cebc");
    s32 Automobile2Fn_00285858(CPad* pad) __asm__("FUN_00285858");
    s32 Automobile2Fn_00285700(CPad* pad) __asm__("FUN_00285700");
    s32 CFont_CountLines(void* text, u32 x, void* rect, s32 unk) __asm__("FUN_003f4308");
    s32 Automobile2Fn_001c2d08(void* mgr) __asm__("FUN_001c2d08");
    s32 Automobile2Fn_001c2de0(void* mgr) __asm__("FUN_001c2de0");
    void Automobile2Fn_001c87d8(void* mgr, s32* out, void* wheelSpeed, u32 soundId, s32 flags) __asm__("FUN_001c87d8");

    // External sound bank handlers called by VehicleAudio_GetSampleForModel
    s32 Automobile2Fn_0015dc50(void* a, s32 b, u16 c) __asm__("FUN_0015dc50");
    s32 Automobile2Fn_0015ddc8(void* a, s32 b, u16 c) __asm__("FUN_0015ddc8");
    s32 Automobile2Fn_0015df40(void* a, s32 b, u16 c) __asm__("FUN_0015df40");
    s32 Automobile2Fn_0015e0b8(void* a, s32 b, u16 c) __asm__("FUN_0015e0b8");
    s32 Automobile2Fn_0015e230(void* a, s32 b, u16 c) __asm__("FUN_0015e230");
    s32 Automobile2Fn_0015e3a8(void* a, s32 b, u16 c) __asm__("FUN_0015e3a8");
    s32 Automobile2Fn_0015e520(void* a, s32 b, u16 c) __asm__("FUN_0015e520");
    s32 Automobile2Fn_0015e698(void* a, s32 b, u16 c) __asm__("FUN_0015e698");
    s32 Automobile2Fn_0015ea70(void* a, s32 b, u16 c) __asm__("FUN_0015ea70");
    s32 Automobile2Fn_0015ebe8(void* a, s32 b, u16 c) __asm__("FUN_0015ebe8");
    s32 Automobile2Fn_0015ed60(void* a, s32 b, u16 c) __asm__("FUN_0015ed60");
    s32 Automobile2Fn_0015eed8(void* a, s32 b, u16 c) __asm__("FUN_0015eed8");
    s32 Automobile2Fn_0015f028(void* a, s32 b, u16 c) __asm__("FUN_0015f028");
    s32 Automobile2Fn_0015f1a0(void* a, s32 b, u16 c) __asm__("FUN_0015f1a0");
    s32 Automobile2Fn_0015f318(void* a, s32 b, u16 c) __asm__("FUN_0015f318");
    s32 Automobile2Fn_0015f490(void* a, s32 b, u16 c) __asm__("FUN_0015f490");
    s32 Automobile2Fn_0015f608(void* a, s32 b, u16 c) __asm__("FUN_0015f608");
    s32 Automobile2Fn_0015f868(void* a, s32 b, u16 c) __asm__("FUN_0015f868");
    s32 Automobile2Fn_0015fae0(void* a, s32 b, u16 c) __asm__("FUN_0015fae0");
    s32 Automobile2Fn_0015fc58(void* a, s32 b, u16 c) __asm__("FUN_0015fc58");
    s32 Automobile2Fn_0015fdd0(void* a, s32 b, u16 c) __asm__("FUN_0015fdd0");
    s32 Automobile2Fn_0015fea0(void* a, s32 b, u16 c) __asm__("FUN_0015fea0");
    s32 Automobile2Fn_00160018(void* a, s32 b, u16 c) __asm__("FUN_00160018");
    s32 Automobile2Fn_00160198(void* a, s32 b, u16 c) __asm__("FUN_00160198");
    s32 Automobile2Fn_00160268(void* a, s32 b, u16 c) __asm__("FUN_00160268");
    s32 Automobile2Fn_001603e0(void* a, s32 b, u16 c) __asm__("FUN_001603e0");
    s32 Automobile2Fn_00160540(void* a, s32 b, u16 c) __asm__("FUN_00160540");
    s32 Automobile2Fn_00160610(void* a, s32 b, u16 c) __asm__("FUN_00160610");
    s32 Automobile2Fn_00160788(void* a, s32 b, u16 c) __asm__("FUN_00160788");
    s32 Automobile2Fn_00160b10(void* a, s32 b, u16 c) __asm__("FUN_00160b10");
    s32 Automobile2Fn_00160be0(void* a, s32 b, u16 c) __asm__("FUN_00160be0");
    s32 Automobile2Fn_00160cb0(void* a, s32 b, u16 c) __asm__("FUN_00160cb0");
    s32 Automobile2Fn_00160d80(void* a, s32 b, u16 c) __asm__("FUN_00160d80");
    s32 Automobile2Fn_00160f28(void* a, s32 b, u16 c) __asm__("FUN_00160f28");
    s32 Automobile2Fn_001610a0(void* a, s32 b, u16 c) __asm__("FUN_001610a0");
    s32 Automobile2Fn_00161218(void* a, s32 b, u16 c) __asm__("FUN_00161218");
    s32 Automobile2Fn_00161270(void* a, s32 b, u16 c) __asm__("FUN_00161270");
    s32 Automobile2Fn_001612c8(void* a, s32 b, u16 c) __asm__("FUN_001612c8");
    s32 Automobile2Fn_00161320(void* a, s32 b, u16 c) __asm__("FUN_00161320");
    s32 Automobile2Fn_00162358(void* a, s32 b, u16 c) __asm__("FUN_00162358");
    s32 Automobile2Fn_00162438(void* a, s32 b, u16 c) __asm__("FUN_00162438");
    s32 Automobile2Fn_001625e0(void* a, s32 b, u16 c) __asm__("FUN_001625e0");
    s32 Automobile2Fn_00162760(void* a, s32 b, u16 c) __asm__("FUN_00162760");
    s32 Automobile2Fn_001628e0(void* a, s32 b, u16 c) __asm__("FUN_001628e0");
    s32 Automobile2Fn_00162a28(void* a, s32 b, u16 c) __asm__("FUN_00162a28");
    s32 Automobile2Fn_00162bc0(void* a, s32 b, u16 c) __asm__("FUN_00162bc0");
    s32 Automobile2Fn_00162d68(void* a, s32 b, u16 c) __asm__("FUN_00162d68");
    s32 Automobile2Fn_00162ef8(void* a, s32 b, u16 c) __asm__("FUN_00162ef8");
    s32 Automobile2Fn_00163058(void* a, s32 b, u16 c) __asm__("FUN_00163058");
    s32 Automobile2Fn_00163208(void* a, s32 b, u16 c) __asm__("FUN_00163208");
    s32 Automobile2Fn_001633b0(void* a, s32 b, u16 c) __asm__("FUN_001633b0");
    s32 Automobile2Fn_00163548(void* a, s32 b, u16 c) __asm__("FUN_00163548");
    s32 Automobile2Fn_00163780(void* a, s32 b, u16 c) __asm__("FUN_00163780");
    s32 Automobile2Fn_001638f8(void* a, s32 b, u16 c) __asm__("FUN_001638f8");
    s32 Automobile2Fn_00163a70(void* a, s32 b, u16 c) __asm__("FUN_00163a70");
    s32 Automobile2Fn_00163be8(void* a, s32 b, u16 c) __asm__("FUN_00163be8");
    s32 Automobile2Fn_00163d60(void* a, s32 b, u16 c) __asm__("FUN_00163d60");
    s32 Automobile2Fn_00163ed8(void* a, s32 b, u16 c) __asm__("FUN_00163ed8");
    s32 Automobile2Fn_00164050(void* a, s32 b, u16 c) __asm__("FUN_00164050");
    s32 Automobile2Fn_001641c8(void* a, s32 b, u16 c) __asm__("FUN_001641c8");
    s32 Automobile2Fn_00164340(void* a, s32 b, u16 c) __asm__("FUN_00164340");
    s32 Automobile2Fn_001644b8(void* a, s32 b, u16 c) __asm__("FUN_001644b8");
    s32 Automobile2Fn_001647a8(void* a, s32 b, u16 c) __asm__("FUN_001647a8");
    s32 Automobile2Fn_00164920(void* a, s32 b, u16 c) __asm__("FUN_00164920");
    s32 Automobile2Fn_00164a98(void* a, s32 b, u16 c) __asm__("FUN_00164a98");
    s32 Automobile2Fn_00164c00(void* a, s32 b, u16 c) __asm__("FUN_00164c00");
    s32 Automobile2Fn_00164d78(void* a, s32 b, u16 c) __asm__("FUN_00164d78");
    s32 Automobile2Fn_00164ef0(void* a, s32 b, u16 c) __asm__("FUN_00164ef0");
    s32 Automobile2Fn_00165068(void* a, s32 b, u16 c) __asm__("FUN_00165068");
    s32 Automobile2Fn_001651e0(void* a, s32 b, u16 c) __asm__("FUN_001651e0");
    s32 Automobile2Fn_00165330(void* a, s32 b, u16 c) __asm__("FUN_00165330");
    s32 Automobile2Fn_001654a8(void* a, s32 b, u16 c) __asm__("FUN_001654a8");
    s32 Automobile2Fn_00165620(void* a, s32 b, u16 c) __asm__("FUN_00165620");
    s32 Automobile2Fn_00165798(void* a, s32 b, u16 c) __asm__("FUN_00165798");
    s32 Automobile2Fn_00165910(void* a, s32 b, u16 c) __asm__("FUN_00165910");
    s32 Automobile2Fn_00165a88(void* a, s32 b, u16 c) __asm__("FUN_00165a88");
    s32 Automobile2Fn_00165c00(void* a, s32 b, u16 c) __asm__("FUN_00165c00");
    s32 Automobile2Fn_00165d78(void* a, s32 b, u16 c) __asm__("FUN_00165d78");
    s32 Automobile2Fn_00166068(void* a, s32 b, u16 c) __asm__("FUN_00166068");
    s32 Automobile2Fn_001661e0(void* a, s32 b, u16 c) __asm__("FUN_001661e0");
    s32 Automobile2Fn_00166358(void* a, s32 b, u16 c) __asm__("FUN_00166358");
    s32 Automobile2Fn_001664d0(void* a, s32 b, u16 c) __asm__("FUN_001664d0");
    s32 Automobile2Fn_00166648(void* a, s32 b, u16 c) __asm__("FUN_00166648");
    s32 Automobile2Fn_001667c0(void* a, s32 b, u16 c) __asm__("FUN_001667c0");
    s32 Automobile2Fn_00166938(void* a, s32 b, u16 c) __asm__("FUN_00166938");
}

extern f32 gAutomobile2_004DE2B0[] __asm__("D_004DE2B0");
extern f32 gAutomobile2_004DE2C0[] __asm__("D_004DE2C0");
extern void* gAutomobile2_00487AB0 __asm__("D_00487AB0");
extern u8 AudioManager[] __asm__("D_00514A90");
extern u8 DMAudio[] __asm__("D_00520D60");
extern u8* gAutomobile2_00481A68 __asm__("D_00481A68");
extern void* gAutomobile2_0048F9A8 __asm__("D_0048F9A8");
extern u16 gUString[] __asm__("D_004FF3C8");
extern u16 gAutomobile2_004FF5C8[] __asm__("D_004FF5C8");
extern u32 gAutomobile2_0072CB70[] __asm__("D_0072CB70");
extern s32 gAutomobile2_00487A60 __asm__("D_00487A60");
extern s32 gSfxSampleCount __asm__("D_00481910");

extern "C" {

#ifdef NON_MATCHING
void InitDamageEnginePositions(s32 enable, s32 configId) __asm__("FUN_00154ab8");
void InitDamageEnginePositions(s32 enable, s32 configId) {
    if (configId == -1 && enable != 0) {
        gAutomobile2_004DE2C0[2] = 0.0f;
        gAutomobile2_004DE2B0[0] = -0.5f;
        gAutomobile2_004DE2B0[1] = -0.3f;
        gAutomobile2_004DE2B0[2] = 0.0f;
        gAutomobile2_004DE2C0[0] = -0.1f;
        gAutomobile2_004DE2C0[1] = -0.1f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154ab8);
#endif

void InitDamageEnginePositions(s32 param_1, s32 param_2) __asm__("FUN_00154ab8");

#ifdef NON_MATCHING
void InitAudioScriptObjectDefaults(void) __asm__("FUN_00154b20");
void InitAudioScriptObjectDefaults(void) {
    InitDamageEnginePositions(1, 0xffff);
}
#else
extern "C" {
    void InitAudioScriptObjectDefaults(void) __asm__("FUN_00154b20");
    void* ConstructAudioScriptObject(void* param_1) __asm__("FUN_00154b40");
    void DestroyAudioScriptObject(void* param_1, u32 param_2) __asm__("FUN_00154b68");
    void* AllocAudioScriptObject(s32 size) __asm__("FUN_00154bb0");
    void FreeAudioScriptObject(void* param_1) __asm__("FUN_00154be0");
    void FrameUpdateCallBackVelocityOnly(void* param_1, void* param_2) __asm__("FUN_001552f8");
    u32 Automobile2Fn_001566e0(s32 param_1) __asm__("FUN_001566e0");
    void Automobile2Fn_00156e38(void* param_1) __asm__("FUN_00156e38");
    f32 Automobile2Fn_00157720(void* param_1, u16 param_2) __asm__("FUN_00157720");
    s32 Automobile2Fn_00158de0(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_00158de0");
    s32 Automobile2Fn_00158eb0(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_00158eb0");
    s32 Automobile2Fn_00159378(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_00159378");
    s32 VehicleAudio_GetSample_15B5A8(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015b5a8");
    s32 VehicleAudio_GetSample_15B970(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015b970");
    s32 VehicleAudio_GetSample_15C428(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015c428");
    s32 VehicleAudio_GetSample_15C4F8(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015c4f8");
    s32 VehicleAudio_GetSample_15C5C8(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015c5c8");
    s32 VehicleAudio_GetSample_15C970(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015c970");
    s32 VehicleAudio_GetSample_15CA40(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015ca40");
    s32 VehicleAudio_GetSample_15CB10(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015cb10");
    s32 VehicleAudio_GetSample_15CBF0(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015cbf0");
    s32 VehicleAudio_GetSample_15CDD0(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015cdd0");
    s32 VehicleAudio_GetSample_15D1A0(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015d1a0");
    s32 VehicleAudio_GetSample_15D270(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015d270");
    s32 VehicleAudio_GetSample_15D428(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015d428");
}

void InitAudioScriptObjectDefaults(void) {
    InitDamageEnginePositions(1, 0xffff);
}
#endif

void* ConstructAudioScriptObject(void* param_1) __asm__("FUN_00154b40");
void ResetAudioScriptObject(u16* param_1) __asm__("FUN_00154c08");
void FreeAudioScriptObject(void* param_1) __asm__("FUN_00154be0");
void* AllocAudioScriptObject(s32 size) __asm__("FUN_00154bb0");

#ifdef NON_MATCHING
void ResetAudioScriptObject(cAudioScriptObject* scriptObject) __asm__("FUN_00154c08");

cAudioScriptObject* ConstructAudioScriptObject(cAudioScriptObject* scriptObject) __asm__("FUN_00154b40");
cAudioScriptObject* ConstructAudioScriptObject(cAudioScriptObject* scriptObject) {
    ResetAudioScriptObject(scriptObject);
    return scriptObject;
}
#else
void* ConstructAudioScriptObject(void* param_1) {
    ResetAudioScriptObject((u16*)param_1);
    return param_1;
}
#endif

#ifdef NON_MATCHING
void DestroyAudioScriptObject(cAudioScriptObject* scriptObject, u32 flags) __asm__("FUN_00154b68");
void DestroyAudioScriptObject(cAudioScriptObject* scriptObject, u32 flags) {
    ResetAudioScriptObject(scriptObject);
    if ((flags & 1) != 0) {
        FreeAudioScriptObject(scriptObject);
    }
}
#else
void DestroyAudioScriptObject(void* param_1, u32 param_2) {
    ResetAudioScriptObject((u16*)param_1);
    if (param_2 & 1) {
        FreeAudioScriptObject(param_1);
    }
}
#endif

#ifdef NON_MATCHING
void* AllocAudioScriptObject(s32 size) __asm__("FUN_00154bb0");
void* AllocAudioScriptObject(s32 size) {
    (void)size;
    return Automobile2Fn_00473108(gAutomobile2_00487AB0);
}
#else
void* AllocAudioScriptObject(s32 size) {
    return Automobile2Fn_00473108(gAutomobile2_00487AB0);
}
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile2", func_00154BD8);

#ifdef NON_MATCHING
void FreeAudioScriptObject(void* scriptObject) __asm__("FUN_00154be0");
void FreeAudioScriptObject(void* scriptObject) {
    Automobile2Fn_004731a8(gAutomobile2_00487AB0, scriptObject);
}
#else
void FreeAudioScriptObject(void* param_1) {
    Automobile2Fn_004731a8(gAutomobile2_00487AB0, param_1);
}
#endif

#ifdef NON_MATCHING
void ResetAudioScriptObject(cAudioScriptObject* scriptObject) __asm__("FUN_00154c08");
void ResetAudioScriptObject(cAudioScriptObject* scriptObject) {
    scriptObject->AudioId = 0x59;
    scriptObject->AudioEntity = -5;
    scriptObject->m_nOwner = 0;
    scriptObject->Posn.x = 0.0f;
    scriptObject->Posn.y = 0.0f;
    scriptObject->Posn.z = 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154c08);
#endif
INCLUDE_ASM("asm/nonmatchings/automobile2", func_00154C30);

#ifdef NON_MATCHING
void PlayOneShotScriptObject(u8 soundId, const CVectorPad& pos, s32 owner) __asm__("FUN_00154c38");
void PlayOneShotScriptObject(u8 soundId, const CVectorPad& pos, s32 owner) {
    if (owner == 0 ||
        reinterpret_cast<cAudioManager*>(AudioManager)->IsScriptSoundPlaying(soundId, pos, owner) == 0) {
        cAudioScriptObject* scriptObject =
            static_cast<cAudioScriptObject*>(ConstructAudioScriptObject(AllocAudioScriptObject(0x30)));
        if (scriptObject != NULL) {
            scriptObject->Posn.x = pos.x;
            scriptObject->Posn.y = pos.y;
            scriptObject->Posn.z = pos.z;
            scriptObject->Posn.pad = pos.pad;
            scriptObject->AudioId = soundId;
            scriptObject->AudioEntity = -5;
            scriptObject->m_nOwner = owner;
            reinterpret_cast<cAudioManager*>(AudioManager)->QueueScriptSound(soundId, pos, owner);
            Automobile2Fn_002fa740(DMAudio, scriptObject);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154c38);
#endif

CInstanceNode* InstanceList_GetNode(CAnimBlendAssociation* assoc, s32 index) __asm__("FUN_0018ec88");
CAnimBlendSequence* InstanceNode_GetSequence(CInstanceNode* node) __asm__("FUN_00281300");
void InstanceNode_FindKeyFrame(f32 time, CInstanceNode* node) __asm__("FUN_00280f98");
void InstanceNode_GetCurrentTranslationCompressed(
    f32 weight, CInstanceNode* node, CVector* outTrans) __asm__("FUN_00280c80");
void InstanceNode_GetEndTranslationCompressed(
    f32 weight, CInstanceNode* node, CVector* outTrans) __asm__("FUN_00280e68");
s32 InstanceNode_UpdateCompressed(f32 weight, CInstanceNode* node, CVector* outTrans, CQuaternion* outRot) __asm__("FUN_002805f0");
void ClumpData_ForEach(CAnimBlendClumpData* clumpData, void (*callback)(void*, void*), void* data) __asm__("FUN_00401ad8");
void UpdateClumpEffectNodes(const CAnimBlendClumpEffectEntry* entries, CAnimBlendSelection* selection, s32 count) __asm__("FUN_00154f70");
void UpdateClumpEffectEntry(void* rawEntry, void* rawSelection) __asm__("FUN_00155068");
void FrameUpdateCallBackVelocityOnly(void* param_1, void* param_2) __asm__("FUN_001552f8");
void FrameUpdateCallBackWithVelocityExtractionSkinnedCompressed(
    CAnimBlendClumpEffectEntry* entry, CAnimBlendSelection* selection) __asm__("FUN_00155338");
void FrameUpdateCallBackWith3dVelocityExtractionSkinnedCompressed(
    CAnimBlendClumpEffectEntry* entry, CAnimBlendSelection* selection) __asm__("FUN_001557e0");
void FrameUpdateCallBackNonSkinnedCompressed(void* rawEntry, void* rawSelection) __asm__("FUN_00155c08");
void FrameUpdateCallBackWithVelocityExtractionNonSkinnedCompressed(
    CAnimBlendClumpEffectEntry* entry, CAnimBlendSelection* selection) __asm__("FUN_00155e88");
void FrameUpdateCallBackWith3dVelocityExtractionNonSkinnedCompressed(
    CAnimBlendClumpEffectEntry* entry, CAnimBlendSelection* selection) __asm__("FUN_00156298");
s32 AnimBlendAssociation_UpdateTime(f32 timeDelta, f32 relSpeed, CAnimBlendAssociation* assoc) __asm__("FUN_00156710");

#ifdef NON_MATCHING
void UpdateClumpEffects(f32 timeStep, CRpClumpAnimPlugin* clump, s32 visible) __asm__("FUN_00154d10");
void UpdateClumpEffects(f32 timeStep, CRpClumpAnimPlugin* clump, s32 visible) {
    CAnimBlendClumpData* clumpData = clump->m_pAnimData;
    f32 blendScaleSum = 0.0f;
    f32 blendWeightSum = 0.0f;
    gAutomobile2_00481A68 = reinterpret_cast<u8*>(clumpData);
    if (clumpData->m_pNext != NULL) {
        CAnimBlendSelection selection;
        selection.m_bUsePartialBlend = 0;
        s32 nodeCount = 0;
        CAnimBlendAssociation* assoc = clumpData->m_pNext;
        CAnimBlendAssociation* nextAssoc;
        do {
            nextAssoc = assoc->m_pNext;
            if ((timeStep == 0.0f || AnimBlendAssociation_UpdateBlend(timeStep, assoc) != 0) &&
                assoc->m_pHierarchy->m_pSequences != NULL) {
                selection.m_apNodes[nodeCount] = InstanceList_GetNode(assoc, 0);
                nodeCount++;
                if ((assoc->m_nFlags & ASSOC_MOVEMENT) == 0) {
                    selection.m_bUsePartialBlend = 1;
                } else {
                    blendWeightSum += assoc->m_fBlendAmount;
                    blendScaleSum +=
                        (assoc->m_pHierarchy->m_fTotalTime / assoc->m_fSpeed) *
                        assoc->m_fBlendAmount;
                }
            }
            assoc = nextAssoc;
        } while (nextAssoc != NULL && nodeCount < 0xb);
        selection.m_apNodes[nodeCount] = NULL;

        u8* firstEntryFlags;
        if (visible == 0) {
            ClumpData_ForEach(clumpData, FrameUpdateCallBackVelocityOnly, &selection);
            firstEntryFlags = reinterpret_cast<u8*>(clumpData->m_pEntries);
            *firstEntryFlags |= 0x20;
        } else {
            if ((*reinterpret_cast<u8*>(clumpData->m_pEntries) & 0x20) != 0) {
                UpdateClumpEffectNodes(clumpData->m_pEntries, &selection, clumpData->m_nNumFrames);
            }
            if (IsClumpSkinned(clump) == 0) {
                ClumpData_ForEach(clumpData, FrameUpdateCallBackNonSkinnedCompressed, &selection);
            } else {
                ClumpData_ForEach(clumpData, UpdateClumpEffectEntry, &selection);
            }
            firstEntryFlags = reinterpret_cast<u8*>(clumpData->m_pEntries);
            *firstEntryFlags &= 0xdf;
        }

        if (0.0f < timeStep) {
            for (assoc = clumpData->m_pNext; assoc != NULL; assoc = assoc->m_pNext) {
                if (blendScaleSum == 0.0f) {
                    AnimBlendAssociation_UpdateTime(timeStep, 1.0f, assoc);
                } else {
                    AnimBlendAssociation_UpdateTime(timeStep, blendWeightSum / blendScaleSum, assoc);
                }
            }
        }
        RwFrameUpdateObjects(clump->m_pFrame);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154d10);
INCLUDE_ASM("asm/nonmatchings/automobile2", func_00154F6C);
#endif

#ifdef NON_MATCHING
void UpdateClumpEffectNodes(const CAnimBlendClumpEffectEntry* entries, CAnimBlendSelection* selection, s32 count) {
    CInstanceNode** nodeSlot = &selection->m_apNodes[0];
    CInstanceNode* baseNode = *nodeSlot;
    if (baseNode != NULL) {
        do {
            CAnimBlendAssociation* assoc =
                reinterpret_cast<CAnimBlendAssociation*>(baseNode->m_pParent);
            if (0 < count) {
                const CAnimBlendClumpEffectEntry* entry = entries;
                for (s32 i = 0; i < count; i++) {
                    if ((entry->m_nFlags & 8) == 0 ||
                        reinterpret_cast<CAnimBlendClumpData*>(gAutomobile2_00481A68)->m_pVelocity2d == NULL) {
                        CInstanceNode* node = baseNode + i;
                        if (InstanceNode_GetSequence(node) != NULL) {
                            InstanceNode_FindKeyFrame(assoc->m_fCurrentTime - assoc->m_fTimeStep, node);
                        }
                    }
                    entry++;
                }
            }
            nodeSlot++;
            baseNode = *nodeSlot;
        } while (baseNode != NULL);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00154f70);
#endif

#ifdef NON_MATCHING
void UpdateClumpEffectEntry(void* rawEntry, void* rawSelection) {
    CAnimBlendClumpEffectEntry* entry = static_cast<CAnimBlendClumpEffectEntry*>(rawEntry);
    CAnimBlendSelection* selection = static_cast<CAnimBlendSelection*>(rawSelection);
    CAnimBlendClumpData* clumpData = reinterpret_cast<CAnimBlendClumpData*>(gAutomobile2_00481A68);
    if ((entry->m_nFlags & 8) == 0 || clumpData->m_pVelocity2d == NULL) {
        f32 accumulatedX = 0.0f;
        f32 accumulatedY = 0.0f;
        f32 accumulatedZ = 0.0f;
        RpHAnimStdKeyFrame* transform = reinterpret_cast<RpHAnimStdKeyFrame*>(entry->m_pData);
        CQuaternion quat;
        Automobile2Fn_00473238(0.0f, 0.0f, 0.0f, 0.0f, &quat);
        f32 partialBlend = 0.0f;
        CInstanceNode** nodeSlot = &selection->m_apNodes[0];
        if (selection->m_bUsePartialBlend != 0) {
            CInstanceNode** iter = nodeSlot;
            do {
                if (InstanceNode_GetSequence(*iter) != NULL) {
                    CAnimBlendAssociation* assoc =
                        reinterpret_cast<CAnimBlendAssociation*>((*iter)->m_pParent);
                    if ((assoc->m_nFlags & ASSOC_PARTIAL) != 0) {
                        partialBlend += assoc->m_fBlendAmount;
                    }
                }
                iter++;
            } while (*iter != NULL);
        }
        bool hasTranslation = false;
        if (*nodeSlot != NULL) {
            CInstanceNode** iter = nodeSlot;
            do {
                CInstanceNode* node = *iter;
                if (InstanceNode_GetSequence(node) != NULL) {
                    CVector trans;
                    CQuaternion rot;
                    InstanceNode_UpdateCompressed(1.0f - partialBlend, node, &trans, &rot);
                    if (Automobile2Fn_00405140(&quat, &rot) < 0.0f) {
                        Automobile2Fn_004050f0(&quat, &rot);
                    } else {
                        Automobile2Fn_004050a8(&quat, &rot);
                    }
                    CAnimBlendSequence* seq = InstanceNode_GetSequence(node);
                    if ((seq->m_nFlags & 2) != 0) {
                        hasTranslation = true;
                        accumulatedX += trans.x;
                        accumulatedY += trans.y;
                        accumulatedZ += trans.z;
                    }
                }
                *iter = node + 1;
                iter++;
            } while (*iter != NULL);
        }
        if ((entry->m_nFlags & 2) == 0) {
            Automobile2Fn_00405010(&quat);
            transform->q.x = quat.x;
            transform->q.y = quat.y;
            transform->q.z = quat.z;
            transform->q.w = quat.w;
        }
        if ((entry->m_nFlags & 4) == 0) {
            if (hasTranslation) {
                transform->t.x = accumulatedX;
                transform->t.y = accumulatedY;
                transform->t.z = accumulatedZ;
            } else {
                transform->t = entry->m_vecOffset;
            }
        }
    } else if ((entry->m_nFlags & 0x10) == 0) {
        FrameUpdateCallBackWithVelocityExtractionSkinnedCompressed(entry, selection);
    } else {
        FrameUpdateCallBackWith3dVelocityExtractionSkinnedCompressed(entry, selection);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00155068);
#endif

#ifdef NON_MATCHING
void FrameUpdateCallBackVelocityOnly(void* rawEntry, void* rawSelection) __asm__("FUN_001552f8");
void FrameUpdateCallBackVelocityOnly(void* rawEntry, void* rawSelection) {
    CAnimBlendClumpEffectEntry* entry = static_cast<CAnimBlendClumpEffectEntry*>(rawEntry);
    CAnimBlendSelection* selection = static_cast<CAnimBlendSelection*>(rawSelection);
    CAnimBlendClumpData* clumpData = reinterpret_cast<CAnimBlendClumpData*>(gAutomobile2_00481A68);
    if ((entry->m_nFlags & 8) != 0 && clumpData->m_pVelocity2d != NULL) {
        FrameUpdateCallBackWithVelocityExtractionSkinnedCompressed(entry, selection);
    }
}
#else
void FrameUpdateCallBackVelocityOnly(void* param_1, void* param_2) {
    if ((*(u8*)param_1 & 8) != 0 && *(s32*)(gAutomobile2_00481A68 + 0xc) != 0) {
        FrameUpdateCallBackWithVelocityExtractionSkinnedCompressed(
            static_cast<CAnimBlendClumpEffectEntry*>(param_1),
            static_cast<CAnimBlendSelection*>(param_2));
    }
}
#endif

#ifdef NON_MATCHING
void FrameUpdateCallBackWithVelocityExtractionSkinnedCompressed(
    CAnimBlendClumpEffectEntry* entry, CAnimBlendSelection* selection) {
    f32 curX = 0.0f;
    f32 curY = 0.0f;
    f32 transX = 0.0f;
    f32 transY = 0.0f;
    f32 endX = 0.0f;
    f32 endY = 0.0f;
    f32 posX = 0.0f;
    f32 posY = 0.0f;
    f32 posZ = 0.0f;
    bool looped = false;
    CVector vec;
    CQuaternion nodeRot;
    CQuaternion rot;
    RpHAnimStdKeyFrame* transform =
        reinterpret_cast<RpHAnimStdKeyFrame*>(entry->m_pData);

    Automobile2Fn_00473238(0.0f, 0.0f, 0.0f, 0.0f, &rot);
    f32 totalBlendAmount = 0.0f;
    if (selection->m_apNodes[0] != NULL) {
        CInstanceNode** nodeSlot = &selection->m_apNodes[0];
        if (selection->m_bUsePartialBlend != 0) {
            CInstanceNode** iter = nodeSlot;
            do {
                CInstanceNode* node = *iter;
                if (InstanceNode_GetSequence(node) != NULL) {
                    CAnimBlendAssociation* assoc =
                        reinterpret_cast<CAnimBlendAssociation*>(node->m_pParent);
                    if ((assoc->m_nFlags & ASSOC_PARTIAL) != 0) {
                        totalBlendAmount += assoc->m_fBlendAmount;
                    }
                }
                iter++;
            } while (*iter != NULL);
        }
        CInstanceNode** iter = nodeSlot;
        do {
            CInstanceNode* node = *iter;
            if (InstanceNode_GetSequence(node) != NULL) {
                CAnimBlendSequence* sequence = InstanceNode_GetSequence(node);
                CAnimBlendAssociation* assoc =
                    reinterpret_cast<CAnimBlendAssociation*>(node->m_pParent);
                if (sequence->HasTranslation() &&
                    (assoc->m_nFlags & ASSOC_HAS_TRANSLATION) != 0) {
                    InstanceNode_GetCurrentTranslationCompressed(
                        1.0f - totalBlendAmount, node, &vec);
                    curY += vec.y;
                    if (static_cast<s8>(assoc->m_nFlags) < 0) {
                        curX += vec.x;
                    }
                }
            }
            iter++;
        } while (*iter != NULL);
        iter = nodeSlot;
        do {
            CInstanceNode* node = *iter;
            if (InstanceNode_GetSequence(node) != NULL) {
                s32 nodelooped = InstanceNode_UpdateCompressed(
                    1.0f - totalBlendAmount, node, &vec, &nodeRot);
                f32 dot = Automobile2Fn_00405140(&rot, &nodeRot);
                if (dot < 0.0f) {
                    Automobile2Fn_004050f0(&rot, &nodeRot);
                } else {
                    Automobile2Fn_004050a8(&rot, &nodeRot);
                }
                CAnimBlendSequence* sequence = InstanceNode_GetSequence(node);
                if (sequence->HasTranslation()) {
                    posX += vec.x;
                    posY += vec.y;
                    posZ += vec.z;
                    CAnimBlendAssociation* assoc =
                        reinterpret_cast<CAnimBlendAssociation*>(node->m_pParent);
                    if ((assoc->m_nFlags & ASSOC_HAS_TRANSLATION) != 0) {
                        transY += vec.y;
                        if (static_cast<s8>(assoc->m_nFlags) < 0) {
                            transX += vec.x;
                        }
                        looped = looped || (nodelooped != 0);
                        if (nodelooped != 0) {
                            InstanceNode_GetEndTranslationCompressed(
                                1.0f - totalBlendAmount, node, &vec);
                            endY += vec.y;
                            if (static_cast<s8>(assoc->m_nFlags) < 0) {
                                endX += vec.x;
                            }
                        }
                    }
                }
            }
            *iter = node + 1;
            iter++;
        } while (*iter != NULL);

        if ((entry->m_nFlags & ANIM_FRAME_IGNORE_ROTATION) == 0) {
            Automobile2Fn_00405010(&rot);
            transform->q.x = rot.x;
            transform->q.y = rot.y;
            transform->q.z = rot.z;
            transform->q.w = rot.w;
        }
        if ((entry->m_nFlags & ANIM_FRAME_IGNORE_TRANSLATION) == 0) {
            CAnimBlendClumpData* clumpData =
                reinterpret_cast<CAnimBlendClumpData*>(gAutomobile2_00481A68);
            clumpData->m_pVelocity2d->x = transX - curX;
            clumpData->m_pVelocity2d->y = transY - curY;
            if (looped) {
                clumpData->m_pVelocity2d->x += endX;
                clumpData->m_pVelocity2d->y += endY;
            }
            transform->t.x = posX - transX;
            transform->t.y = posY - transY;
            transform->t.z = posZ;
            if (transform->t.z >= -0.8f) {
                if (transform->t.z < -0.4f) {
                    transform->t.z +=
                        entry->m_vecOffset.z * (transform->t.z * 2.5f + 2.0f);
                } else {
                    transform->t.z += entry->m_vecOffset.z;
                }
            }
            transform->t.x += entry->m_vecOffset.x;
            transform->t.y += entry->m_vecOffset.y;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00155338);
#endif

#ifdef NON_MATCHING
void FrameUpdateCallBackWith3dVelocityExtractionSkinnedCompressed(
    CAnimBlendClumpEffectEntry* entry, CAnimBlendSelection* selection) {
    bool looped = false;
    f32 totalBlendAmount = 0.0f;
    f32 curX = 0.0f;
    f32 curY = 0.0f;
    f32 curZ = 0.0f;
    f32 transX = 0.0f;
    f32 transY = 0.0f;
    f32 transZ = 0.0f;
    f32 endX = 0.0f;
    f32 endY = 0.0f;
    f32 endZ = 0.0f;
    f32 posX = 0.0f;
    f32 posY = 0.0f;
    f32 posZ = 0.0f;
    CVector vec;
    CQuaternion nodeRot;
    CQuaternion rot;
    RpHAnimStdKeyFrame* transform =
        reinterpret_cast<RpHAnimStdKeyFrame*>(entry->m_pData);

    Automobile2Fn_00473238(0.0f, 0.0f, 0.0f, 0.0f, &rot);
    if (selection->m_bUsePartialBlend != 0) {
        CInstanceNode** iter = &selection->m_apNodes[0];
        do {
            CInstanceNode* node = *iter;
            if (InstanceNode_GetSequence(node) != NULL) {
                CAnimBlendAssociation* assoc =
                    reinterpret_cast<CAnimBlendAssociation*>(node->m_pParent);
                if ((assoc->m_nFlags & ASSOC_PARTIAL) != 0) {
                    totalBlendAmount += assoc->m_fBlendAmount;
                }
            }
            iter++;
        } while (*iter != NULL);
    }
    {
        CInstanceNode** iter = &selection->m_apNodes[0];
        do {
            CInstanceNode* node = *iter;
            if (InstanceNode_GetSequence(node) != NULL) {
                CAnimBlendSequence* sequence = InstanceNode_GetSequence(node);
                CAnimBlendAssociation* assoc =
                    reinterpret_cast<CAnimBlendAssociation*>(node->m_pParent);
                if (sequence->HasTranslation() &&
                    (assoc->m_nFlags & ASSOC_HAS_TRANSLATION) != 0) {
                    InstanceNode_GetCurrentTranslationCompressed(
                        1.0f - totalBlendAmount, node, &vec);
                    curX += vec.x;
                    curY += vec.y;
                    curZ += vec.z;
                }
            }
            iter++;
        } while (*iter != NULL);
    }
    {
        CInstanceNode** iter = &selection->m_apNodes[0];
        do {
            CInstanceNode* node = *iter;
            if (InstanceNode_GetSequence(node) != NULL) {
                f32 weight = 1.0f - totalBlendAmount;
                s32 nodelooped = InstanceNode_UpdateCompressed(
                    weight, node, &vec, &nodeRot);
                Automobile2Fn_004050a8(&rot, &nodeRot);
                CAnimBlendSequence* sequence = InstanceNode_GetSequence(node);
                if (sequence->HasTranslation()) {
                    posX += vec.x;
                    posY += vec.y;
                    posZ += vec.z;
                    CAnimBlendAssociation* assoc =
                        reinterpret_cast<CAnimBlendAssociation*>(node->m_pParent);
                    if ((assoc->m_nFlags & ASSOC_HAS_TRANSLATION) != 0) {
                        looped = looped || (nodelooped != 0);
                        transX += vec.x;
                        transY += vec.y;
                        transZ += vec.z;
                        if (nodelooped != 0) {
                            InstanceNode_GetEndTranslationCompressed(
                                weight, node, &vec);
                            endX += vec.x;
                            endY += vec.y;
                            endZ += vec.z;
                        }
                    }
                }
            }
            *iter = node + 1;
            iter++;
        } while (*iter != NULL);
    }

    if ((entry->m_nFlags & ANIM_FRAME_IGNORE_ROTATION) == 0) {
        Automobile2Fn_00405010(&rot);
        transform->q.x = rot.x;
        transform->q.y = rot.y;
        transform->q.z = rot.z;
        transform->q.w = rot.w;
    }
    if ((entry->m_nFlags & ANIM_FRAME_IGNORE_TRANSLATION) == 0) {
        CAnimBlendClumpData* clumpData =
            reinterpret_cast<CAnimBlendClumpData*>(gAutomobile2_00481A68);
        clumpData->m_pVelocity3d->x = transX - curX;
        clumpData->m_pVelocity3d->y = transY - curY;
        clumpData->m_pVelocity3d->z = transZ - curZ;
        clumpData->m_pVelocity3d->pad = 0.0f;
        if (looped) {
            clumpData->m_pVelocity3d->x += endX;
            clumpData->m_pVelocity3d->y += endY;
            clumpData->m_pVelocity3d->z += endZ;
        }
        transform->t.x = (posX - transX) + entry->m_vecOffset.x;
        transform->t.y = (posY - transY) + entry->m_vecOffset.y;
        transform->t.z = (posZ - transZ) + entry->m_vecOffset.z;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001557e0);
#endif

#ifdef NON_MATCHING
void FrameUpdateCallBackNonSkinnedCompressed(void* rawEntry, void* rawSelection) {
    CAnimBlendClumpEffectEntry* entry =
        static_cast<CAnimBlendClumpEffectEntry*>(rawEntry);
    CAnimBlendSelection* selection =
        static_cast<CAnimBlendSelection*>(rawSelection);
    if ((entry->m_nFlags & ANIM_FRAME_VELOCITY_EXTRACTION) == 0 ||
        reinterpret_cast<CAnimBlendClumpData*>(gAutomobile2_00481A68)->m_pVelocity2d == NULL) {
        f32 totalBlendAmount = 0.0f;
        RwFrame* frame = reinterpret_cast<RwFrame*>(entry->m_pData);
        CMatrix* matrix = &frame->modelling;
        f32 posX = 0.0f;
        f32 posY = 0.0f;
        f32 posZ = 0.0f;
        CVector vec;
        CQuaternion nodeRot;
        CQuaternion rot;

        Automobile2Fn_00473238(0.0f, 0.0f, 0.0f, 0.0f, &rot);
        if (selection->m_bUsePartialBlend != 0 &&
            selection->m_apNodes[0] != NULL) {
            CInstanceNode** iter = &selection->m_apNodes[0];
            do {
                CInstanceNode* node = *iter;
                if (InstanceNode_GetSequence(node) != NULL) {
                    CAnimBlendAssociation* assoc =
                        reinterpret_cast<CAnimBlendAssociation*>(node->m_pParent);
                    if ((assoc->m_nFlags & ASSOC_PARTIAL) != 0) {
                        totalBlendAmount += assoc->m_fBlendAmount;
                    }
                }
                iter++;
            } while (*iter != NULL);
        }
        if (selection->m_apNodes[0] != NULL) {
            CInstanceNode** iter = &selection->m_apNodes[0];
            do {
                CInstanceNode* node = *iter;
                if (InstanceNode_GetSequence(node) != NULL) {
                    InstanceNode_UpdateCompressed(
                        1.0f - totalBlendAmount, node, &vec, &nodeRot);
                    CAnimBlendSequence* sequence = InstanceNode_GetSequence(node);
                    if (sequence->HasTranslation()) {
                        posX += vec.x;
                        posY += vec.y;
                        posZ += vec.z;
                    }
                    Automobile2Fn_004050a8(&rot, &nodeRot);
                }
                *iter = node + 1;
                iter++;
            } while (*iter != NULL);
        }

        if ((entry->m_nFlags & ANIM_FRAME_IGNORE_ROTATION) == 0) {
            matrix->right.x = 1.0f;
            matrix->right.y = 0.0f;
            matrix->right.z = 0.0f;
            matrix->up.x = 0.0f;
            matrix->up.y = 1.0f;
            matrix->up.z = 0.0f;
            matrix->at.x = 0.0f;
            matrix->at.y = 0.0f;
            matrix->at.z = 1.0f;
            matrix->pos.x = 0.0f;
            matrix->pos.y = 0.0f;
            matrix->pos.z = 0.0f;
            Automobile2Fn_00405010(&rot);
            Automobile2Fn_00404d70(&rot, matrix);
        }
        if ((entry->m_nFlags & ANIM_FRAME_IGNORE_TRANSLATION) == 0) {
            matrix->pos.x = posX + entry->m_vecOffset.x;
            matrix->pos.y = posY + entry->m_vecOffset.y;
            matrix->pos.z = posZ + entry->m_vecOffset.z;
        }
    } else if ((entry->m_nFlags & ANIM_FRAME_VELOCITY_EXTRACTION_3D) == 0) {
        FrameUpdateCallBackWithVelocityExtractionNonSkinnedCompressed(entry, selection);
    } else {
        FrameUpdateCallBackWith3dVelocityExtractionNonSkinnedCompressed(entry, selection);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00155c08);
#endif

#ifdef NON_MATCHING
void FrameUpdateCallBackWithVelocityExtractionNonSkinnedCompressed(
    CAnimBlendClumpEffectEntry* entry, CAnimBlendSelection* selection) {
    bool looped = false;
    f32 totalBlendAmount = 0.0f;
    RwFrame* frame = reinterpret_cast<RwFrame*>(entry->m_pData);
    CMatrix* matrix = &frame->modelling;
    f32 curX = 0.0f, curY = 0.0f;
    f32 transX = 0.0f, transY = 0.0f;
    f32 posX = 0.0f, posY = 0.0f, posZ = 0.0f;
    f32 endX = 0.0f, endY = 0.0f;
    CVector vec;
    CQuaternion rot;
    CQuaternion nodeRot;
    Automobile2Fn_00473238(0.0f, 0.0f, 0.0f, 0.0f, &rot);

    CInstanceNode** nodeSlot = &selection->m_apNodes[0];
    if (selection->m_bUsePartialBlend != 0) {
        for (CInstanceNode** slot = nodeSlot; *slot != NULL; slot++) {
            if (InstanceNode_GetSequence(*slot) != NULL) {
                CAnimBlendAssociation* assoc =
                    reinterpret_cast<CAnimBlendAssociation*>((*slot)->m_pParent);
                if ((assoc->m_nFlags & ASSOC_PARTIAL) != 0) {
                    totalBlendAmount += assoc->m_fBlendAmount;
                }
            }
        }
    }
    for (CInstanceNode** slot = nodeSlot; *slot != NULL; slot++) {
        if (InstanceNode_GetSequence(*slot) != NULL) {
            CAnimBlendSequence* sequence = InstanceNode_GetSequence(*slot);
            CAnimBlendAssociation* assoc =
                reinterpret_cast<CAnimBlendAssociation*>((*slot)->m_pParent);
            if (sequence->HasTranslation() &&
                (assoc->m_nFlags & ASSOC_HAS_TRANSLATION) != 0) {
                InstanceNode_GetCurrentTranslationCompressed(
                    1.0f - totalBlendAmount, *slot, &vec);
                curY += vec.y;
                if ((assoc->m_nFlags & ASSOC_HAS_X_TRANSLATION) != 0) {
                    curX += vec.x;
                }
            }
        }
    }
    for (CInstanceNode** slot = nodeSlot; *slot != NULL; slot++) {
        if (InstanceNode_GetSequence(*slot) != NULL) {
            f32 weight = 1.0f - totalBlendAmount;
            s32 nodelooped = InstanceNode_UpdateCompressed(weight, *slot, &vec, &nodeRot);
            Automobile2Fn_004050a8(&rot, &nodeRot);
            CAnimBlendSequence* sequence = InstanceNode_GetSequence(*slot);
            if (sequence->HasTranslation()) {
                posX += vec.x;
                posY += vec.y;
                posZ += vec.z;
                CAnimBlendAssociation* assoc =
                    reinterpret_cast<CAnimBlendAssociation*>((*slot)->m_pParent);
                if ((assoc->m_nFlags & ASSOC_HAS_TRANSLATION) != 0) {
                    transY += vec.y;
                    if ((assoc->m_nFlags & ASSOC_HAS_X_TRANSLATION) != 0) {
                        transX += vec.x;
                    }
                    looped = looped || (nodelooped != 0);
                    if (nodelooped != 0) {
                        InstanceNode_GetEndTranslationCompressed(weight, *slot, &vec);
                        endY += vec.y;
                        if ((assoc->m_nFlags & ASSOC_HAS_X_TRANSLATION) != 0) {
                            endX += vec.x;
                        }
                    }
                }
            }
        }
        (*slot)++;
    }

    if ((entry->m_nFlags & ANIM_FRAME_IGNORE_ROTATION) == 0) {
        matrix->right.x = 1.0f;
        matrix->right.y = 0.0f;
        matrix->right.z = 0.0f;
        matrix->up.x = 0.0f;
        matrix->up.y = 1.0f;
        matrix->up.z = 0.0f;
        matrix->at.x = 0.0f;
        matrix->at.y = 0.0f;
        matrix->at.z = 1.0f;
        matrix->pos.x = 0.0f;
        matrix->pos.y = 0.0f;
        matrix->pos.z = 0.0f;
        Automobile2Fn_00405010(&rot);
        Automobile2Fn_00404d70(&rot, matrix);
    }
    if ((entry->m_nFlags & ANIM_FRAME_IGNORE_TRANSLATION) == 0) {
        CAnimBlendClumpData* clumpData =
            reinterpret_cast<CAnimBlendClumpData*>(gAutomobile2_00481A68);
        CVector2D* velocity = clumpData->m_pVelocity2d;
        velocity->x = transX - curX;
        velocity->y = transY - curY;
        if (looped) {
            velocity->x += endX;
            velocity->y += endY;
        }
        matrix->pos.x = posX - transX;
        matrix->pos.y = posY - transY;
        matrix->pos.z = posZ;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00155e88);
#endif

#ifdef NON_MATCHING
void FrameUpdateCallBackWith3dVelocityExtractionNonSkinnedCompressed(
    CAnimBlendClumpEffectEntry* entry, CAnimBlendSelection* selection) {
    bool looped = false;
    f32 totalBlendAmount = 0.0f;
    RwFrame* frame = reinterpret_cast<RwFrame*>(entry->m_pData);
    CMatrix* matrix = &frame->modelling;
    CVector cur;
    CVector trans;
    CVector end;
    CVector pos;
    cur.x = 0.0f; cur.y = 0.0f; cur.z = 0.0f;
    trans.x = 0.0f; trans.y = 0.0f; trans.z = 0.0f;
    end.x = 0.0f; end.y = 0.0f; end.z = 0.0f;
    pos.x = 0.0f; pos.y = 0.0f; pos.z = 0.0f;
    CVector vec;
    CQuaternion rot;
    CQuaternion nodeRot;
    Automobile2Fn_00473238(0.0f, 0.0f, 0.0f, 0.0f, &rot);

    CInstanceNode** nodeSlot = &selection->m_apNodes[0];
    if (selection->m_bUsePartialBlend != 0) {
        for (CInstanceNode** slot = nodeSlot; *slot != NULL; slot++) {
            if (InstanceNode_GetSequence(*slot) != NULL) {
                CAnimBlendAssociation* assoc =
                    reinterpret_cast<CAnimBlendAssociation*>((*slot)->m_pParent);
                if ((assoc->m_nFlags & ASSOC_PARTIAL) != 0) {
                    totalBlendAmount += assoc->m_fBlendAmount;
                }
            }
        }
    }
    for (CInstanceNode** slot = nodeSlot; *slot != NULL; slot++) {
        if (InstanceNode_GetSequence(*slot) != NULL) {
            CAnimBlendSequence* sequence = InstanceNode_GetSequence(*slot);
            CAnimBlendAssociation* assoc =
                reinterpret_cast<CAnimBlendAssociation*>((*slot)->m_pParent);
            if (sequence->HasTranslation() &&
                (assoc->m_nFlags & ASSOC_HAS_TRANSLATION) != 0) {
                InstanceNode_GetCurrentTranslationCompressed(
                    1.0f - totalBlendAmount, *slot, &vec);
                cur.x += vec.x;
                cur.y += vec.y;
                cur.z += vec.z;
            }
        }
    }
    for (CInstanceNode** slot = nodeSlot; *slot != NULL; slot++) {
        if (InstanceNode_GetSequence(*slot) != NULL) {
            f32 weight = 1.0f - totalBlendAmount;
            s32 nodelooped = InstanceNode_UpdateCompressed(weight, *slot, &vec, &nodeRot);
            Automobile2Fn_004050a8(&rot, &nodeRot);
            CAnimBlendSequence* sequence = InstanceNode_GetSequence(*slot);
            if (sequence->HasTranslation()) {
                pos.x += vec.x;
                pos.y += vec.y;
                pos.z += vec.z;
                CAnimBlendAssociation* assoc =
                    reinterpret_cast<CAnimBlendAssociation*>((*slot)->m_pParent);
                if ((assoc->m_nFlags & ASSOC_HAS_TRANSLATION) != 0) {
                    looped = looped || (nodelooped != 0);
                    trans.x += vec.x;
                    trans.y += vec.y;
                    trans.z += vec.z;
                    if (nodelooped != 0) {
                        InstanceNode_GetEndTranslationCompressed(weight, *slot, &vec);
                        end.x += vec.x;
                        end.y += vec.y;
                        end.z += vec.z;
                    }
                }
            }
        }
        (*slot)++;
    }

    if ((entry->m_nFlags & ANIM_FRAME_IGNORE_ROTATION) == 0) {
        matrix->right.x = 1.0f;
        matrix->right.y = 0.0f;
        matrix->right.z = 0.0f;
        matrix->up.x = 0.0f;
        matrix->up.y = 1.0f;
        matrix->up.z = 0.0f;
        matrix->at.x = 0.0f;
        matrix->at.y = 0.0f;
        matrix->at.z = 1.0f;
        matrix->pos.x = 0.0f;
        matrix->pos.y = 0.0f;
        matrix->pos.z = 0.0f;
        Automobile2Fn_00405010(&rot);
        Automobile2Fn_00404d70(&rot, matrix);
    }
    if ((entry->m_nFlags & ANIM_FRAME_IGNORE_TRANSLATION) == 0) {
        CAnimBlendClumpData* clumpData =
            reinterpret_cast<CAnimBlendClumpData*>(gAutomobile2_00481A68);
        CVectorPad* velocity = clumpData->m_pVelocity3d;
        velocity->x = trans.x - cur.x;
        velocity->y = trans.y - cur.y;
        velocity->z = trans.z - cur.z;
        velocity->pad = 0.0f;
        if (looped) {
            velocity->x += end.x;
            velocity->y += end.y;
            velocity->z += end.z;
        }
        matrix->pos.x = (pos.x - trans.x) + entry->m_vecOffset.x;
        matrix->pos.y = (pos.y - trans.y) + entry->m_vecOffset.y;
        matrix->pos.z = (pos.z - trans.z) + entry->m_vecOffset.z;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156298);
#endif

u32 AnimPlugin_GetAnimDataFirstWord(CRpClumpAnimPlugin* plugin) __asm__("FUN_001566e0");

#ifdef NON_MATCHING
u32 AnimPlugin_GetAnimDataFirstWord(CRpClumpAnimPlugin* plugin) {
    u32* animData = reinterpret_cast<u32*>(plugin->m_pAnimData);
    if (Automobile2Fn_00178690() != 0) {
        return *animData;
    }
    return 0;
}
#else
u32 Automobile2Fn_001566e0(s32 param_1) {
    u32* puVar1 = *(u32**)(param_1 + 0x18);
    if (Automobile2Fn_00178690() != 0) {
        return *puVar1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 AnimBlendAssociation_UpdateTime(f32 timeDelta, f32 relSpeed, CAnimBlendAssociation* assoc) {
    if ((assoc->m_nFlags & ASSOC_RUNNING) != 0) {
        f32 totalLength = assoc->m_pHierarchy->m_fTotalTime;
        if (totalLength <= assoc->m_fCurrentTime) {
            assoc->m_nFlags &= ~ASSOC_RUNNING;
        } else {
            f32 speed;
            if ((assoc->m_nFlags & ASSOC_MOVEMENT) == 0) {
                speed = assoc->m_fSpeed;
            } else {
                speed = totalLength * relSpeed;
            }
            f32 timeStep = speed * timeDelta;
            f32 currentTime = assoc->m_fCurrentTime + timeStep;
            assoc->m_fTimeStep = timeStep;
            assoc->m_fCurrentTime = currentTime;
            totalLength = assoc->m_pHierarchy->m_fTotalTime;
            if (totalLength <= currentTime) {
                u32 flags = assoc->m_nFlags;
                if ((flags & ASSOC_REPEAT) == 0) {
                    assoc->m_fCurrentTime = totalLength;
                    if ((flags & ASSOC_FADEOUTWHENDONE) != 0) {
                        assoc->m_nFlags = flags | ASSOC_DELETEFADEDOUT;
                        assoc->m_fBlendDelta = -4.0f;
                    }
                    if (assoc->m_nCallbackType == CAnimBlendAssociation::CB_FINISH) {
                        assoc->m_nCallbackType = CAnimBlendAssociation::CB_NONE;
                        assoc->m_pCallback(assoc, assoc->m_pCallbackArg);
                    }
                } else {
                    assoc->m_fCurrentTime = currentTime - totalLength;
                }
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156710);
#endif

#ifdef NON_MATCHING
s32 AnimBlendAssociation_UpdateBlend(f32 timeDelta, CAnimBlendAssociation* assoc) {
    if (timeDelta < 0.0f) {
        return 1;
    }
    f32 blendAmount = assoc->m_fBlendAmount + assoc->m_fBlendDelta * timeDelta;
    assoc->m_fBlendAmount = blendAmount;
    if (blendAmount <= 0.0f) {
        if (assoc->m_fBlendDelta < 0.0f) {
            assoc->m_fBlendDelta = 0.0f;
            assoc->m_fBlendAmount = 0.0f;
            if ((assoc->m_nFlags & ASSOC_DELETEFADEDOUT) != 0) {
                if ((u32)(assoc->m_nCallbackType - 1) < 2) {
                    assoc->m_pCallback(assoc, assoc->m_pCallbackArg);
                }
                if (assoc != NULL) {
                    Automobile2Fn_0018e610(assoc, 3);
                }
                return 0;
            }
        }
    }
    blendAmount = assoc->m_fBlendAmount;
    if (blendAmount <= 1.0f) {
        return 1;
    }
    assoc->m_fBlendAmount = 1.0f;
    if (0.0f < assoc->m_fBlendDelta) {
        assoc->m_fBlendDelta = 0.0f;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156800);
#endif
INCLUDE_ASM("asm/nonmatchings/automobile2", func_001568F0);

CFrontendScrollList* InitFrontendScrollList(CFrontendScrollList* list) __asm__("FUN_001568f8");
#ifdef NON_MATCHING
CFrontendScrollList* InitFrontendScrollList(CFrontendScrollList* list) {
    GaragesNode_Init(list);
    list->m_vtable = &gAutomobile2_0048F9A8;
    list->m_nOrientation = 1;
    list->m_fScrollSpeed = 0.8f;
    list->m_fScrollAccel = 2.25f;
    list->m_nRowHeight = 8;
    list->m_nListType = 0;
    list->m_fScrollOffset = 0.0f;
    list->m_nLineSpacing = 8;
    list->m_nItemCount = 0;
    list->m_vecItemWidths.m_begin = NULL;
    list->m_vecItemWidths.m_end = NULL;
    list->m_vecItemWidths.m_capacity = NULL;
    list->m_vecItemHeights.m_begin = NULL;
    list->m_vecItemHeights.m_end = NULL;
    list->m_vecItemHeights.m_capacity = NULL;
    list->m_vecItemLineCounts.m_begin = NULL;
    list->m_vecItemLineCounts.m_end = NULL;
    list->m_vecItemLineCounts.m_capacity = NULL;
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001568f8);
#endif

static inline void free_vec_buf(s32 start, s32 end) {
    if (start != 0) {
        if ((u32)(((end - start) >> 2) << 2) < 0x101) {
            StlPoolFree((void*)start);
        } else {
            FreeMemory((void*)start);
        }
    }
}

static inline void free_fx_string(FXString* str) {
    if (str->m_pBegin != NULL) {
        if (static_cast<u32>(str->m_pCap - str->m_pBegin) < 0x101) {
            StlPoolFree(str->m_pBegin);
        } else {
            FreeMemory(str->m_pBegin);
        }
    }
}

void DestroyFrontendScrollList(CFrontendScrollList* list, s32 flags) __asm__("FUN_00156990");
#ifdef NON_MATCHING
void DestroyFrontendScrollList(CFrontendScrollList* list, s32 flags) {
    list->m_vtable = &gAutomobile2_0048F9A8;
    list->m_vecItemWidths.m_end = list->m_vecItemWidths.m_begin;
    list->m_vecItemHeights.m_end = list->m_vecItemHeights.m_begin;
    list->m_vecItemLineCounts.m_end = list->m_vecItemLineCounts.m_begin;
    free_vec_buf(reinterpret_cast<s32>(list->m_vecItemLineCounts.m_begin),
                 reinterpret_cast<s32>(list->m_vecItemLineCounts.m_capacity));
    free_vec_buf(reinterpret_cast<s32>(list->m_vecItemHeights.m_begin),
                 reinterpret_cast<s32>(list->m_vecItemHeights.m_capacity));
    free_vec_buf(reinterpret_cast<s32>(list->m_vecItemWidths.m_begin),
                 reinterpret_cast<s32>(list->m_vecItemWidths.m_capacity));
    GaragesNode_Destroy(list, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156990);
#endif

void FrontendScrollList_ProcessScrollInput(CFrontendScrollList* list) __asm__("FUN_00157988");

void FrontendScrollList_Update(CFrontendScrollList* list) __asm__("FUN_00156ac0");
void FrontendScrollList_Draw(CFrontendScrollList* list) __asm__("FUN_00156d00");
s32 FrontendScrollList_LoadFromXml(CFrontendScrollList* list, void* xmlNode) __asm__("FUN_00156e80");
void FrontendScrollList_GetItemPosition(CFrontendScrollList* list, u32 itemIndex,
                                        u32* outX, u32* outY, u32 lineOffset) __asm__("FUN_00157300");
u16* FrontendScrollList_GetItemText(CFrontendScrollList* list, u32 itemIndex) __asm__("FUN_001574e0");
u32 FrontendScrollList_GetItemCount(CFrontendScrollList* list) __asm__("FUN_00157628");

#ifdef NON_MATCHING
void FrontendScrollList_Update(CFrontendScrollList* list) {
    s32 totalLineCount = 0;
    if ((static_cast<u32>(list->m_nListType) - 1) > 1 && list->m_nOrientation != 0) {
        f32 rect[4];
        Rect_Set(
            static_cast<f32>(list->m_x), static_cast<f32>(list->m_y),
            static_cast<f32>(list->m_x) + static_cast<f32>(list->m_w),
            static_cast<f32>(list->m_y) + static_cast<f32>(list->m_h),
            rect);
        Automobile2Fn_00411d88(list);
        u32 item = 0;
        if (list->m_nItemCount != 0) {
            s32* lineCounts = reinterpret_cast<s32*>(list->m_vecItemLineCounts.m_begin);
            do {
                totalLineCount += lineCounts[item];
                item = (item + 1) & 0xffff;
            } while (item < static_cast<u32>(list->m_nItemCount));
        }
    }
    s32 menu = CMenuManager_GetInstance();
    if (Automobile2Fn_003b62d8(menu) == 1) {
        if (list->m_nOrientation == 4) {
            list->m_fScrollOffset = static_cast<f32>(static_cast<s32>(
                (list->m_h + list->m_nLineSpacing) -
                (list->m_nItemCount * (list->m_nLineSpacing + static_cast<u32>(list->m_nRowHeight)) +
                 totalLineCount * static_cast<u32>(list->m_nRowHeight))));
        } else {
            list->m_fScrollOffset += list->m_fScrollSpeed;
        }
    } else {
        FrontendScrollList_ProcessScrollInput(list);
    }
    u32 orientation = static_cast<u32>(list->m_nOrientation);
    f32 maxScroll = 0.0f;
    if (orientation - 2 < 2) {
        u32 value = list->m_nItemCount *
                        (static_cast<u32>(list->m_nRowHeight) + list->m_nLineSpacing) +
                    totalLineCount * static_cast<u32>(list->m_nRowHeight) +
                    list->m_y + list->m_h;
        maxScroll = static_cast<f32>(static_cast<s32>(value));
    }
    if (orientation < 2) {
        u32 item = 0;
        if (list->m_nItemCount != 0) {
            f32* widths = reinterpret_cast<f32*>(list->m_vecItemWidths.m_begin);
            do {
                maxScroll += *widths;
                widths++;
                item++;
            } while (item < static_cast<u32>(list->m_nItemCount));
        }
        maxScroll += static_cast<f32>(list->m_w);
    }
    if (orientation != 4) {
        if (maxScroll < list->m_fScrollOffset) {
            typedef void (*ScrollListVtableMethod)(CFrontendScrollList*);
            ((ScrollListVtableMethod)list->m_vtable[0x1c / 4])(list);
            list->m_fScrollOffset = 0.0f;
        } else if (list->m_fScrollOffset < 0.0f) {
            list->m_fScrollOffset = maxScroll;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156ac0);
#endif

#ifdef NON_MATCHING
void FrontendScrollList_Draw(CFrontendScrollList* list) {
    u32 lineOffset = 0;
    u32 itemIndex = 0;
    u32 x = 0;
    u32 y = 0;
    f32 rect[4];
    u8 color[4];
    Automobile2Fn_00411d88(list);
    Rect_Set(
        static_cast<f32>(list->m_x), static_cast<f32>(list->m_y),
        static_cast<f32>(list->m_x) + static_cast<f32>(list->m_w),
        static_cast<f32>(list->m_y) + static_cast<f32>(list->m_h),
        rect);
    u8* rawColor = static_cast<u8*>(Font_GetColor());
    color[0] = rawColor[0];
    color[1] = rawColor[1];
    color[2] = rawColor[2];
    color[3] = rawColor[3];
    if (list->m_nItemCount != 0) {
        do {
            FrontendScrollList_GetItemPosition(list, itemIndex & 0xffff, &x, &y, lineOffset & 0xffff);
            if ((x - 1 < 0x1df) && static_cast<s32>(y) > 0 && static_cast<s32>(y) < 0x110) {
                u16* text = FrontendScrollList_GetItemText(list, itemIndex & 0xffff);
                Font_PrintStringInternal(text, static_cast<s32>(x), static_cast<s32>(y), color, rect, 1);
            }
            u32 oldIndex = itemIndex;
            itemIndex++;
            lineOffset += reinterpret_cast<s32*>(list->m_vecItemLineCounts.m_begin)[oldIndex];
        } while (itemIndex < static_cast<u32>(list->m_nItemCount));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156d00);
#endif

void FrontendScrollList_RecalculateLineCounts(CFrontendScrollList* list) __asm__("FUN_00157c28");

void FrontendScrollList_Refresh(CFrontendScrollList* list) __asm__("FUN_00156e38");

#ifdef NON_MATCHING
void FrontendScrollList_Refresh(CFrontendScrollList* list) {
    if (list->m_nListType == 3) {
        list->m_fScrollOffset = 0.0f;
    }
    list->m_nItemCount = FrontendScrollList_GetItemCount(list);
    FrontendScrollList_RecalculateLineCounts(list);
}
#else
void Automobile2Fn_00156e38(void* param_1) {
    u8* iVar2 = (u8*)param_1;
    if (*(s32*)(iVar2 + 0xe0) == 3) {
        *(f32*)(iVar2 + 0xe4) = 0.0f;
    }
    *(u32*)(iVar2 + 0xf4) = FrontendScrollList_GetItemCount(reinterpret_cast<CFrontendScrollList*>(param_1));
    FrontendScrollList_RecalculateLineCounts(reinterpret_cast<CFrontendScrollList*>(param_1));
}
__asm__(".balign 8\n");
#endif

void FrontendScrollList_RecalculateItemWidths(CFrontendScrollList* list) __asm__("FUN_00157798");

#ifdef NON_MATCHING
s32 FrontendScrollList_LoadFromXml(CFrontendScrollList* list, void* xmlNode) {
    FXString key;
    u8 temp[16];
    if (Automobile2Fn_00410ab0(list, xmlNode) == 0) {
        return 0;
    }

    Automobile2Fn_003e29f8(&key, 0xa1, 0);
    void* node = Automobile2Fn_00387ad0(xmlNode, key.m_pBegin);
    free_fx_string(&key);
    if (node != NULL) {
        Automobile2Fn_003e29f8(&key, 0xad, 0);
        const char* attr = Automobile2Fn_00387e40(node, key.m_pBegin);
        free_fx_string(&key);
        if (attr != NULL) {
            InitFXString(&key, attr, temp);
            list->m_nListType = Automobile2Fn_003e2780(&key);
            free_fx_string(&key);
        }
    }

    Automobile2Fn_003e29f8(&key, 0xa2, 0);
    node = Automobile2Fn_00387ad0(xmlNode, key.m_pBegin);
    free_fx_string(&key);
    if (node != NULL) {
        Automobile2Fn_003e29f8(&key, 0xad, 0);
        const char* attr = Automobile2Fn_00387e40(node, key.m_pBegin);
        free_fx_string(&key);
        if (attr != NULL) {
            list->m_fScrollSpeed = Automobile2Fn_004453a8(Automobile2Fn_004605d0(attr));
        }
    }

    Automobile2Fn_003e29f8(&key, 0xa3, 0);
    node = Automobile2Fn_00387ad0(xmlNode, key.m_pBegin);
    free_fx_string(&key);
    if (node != NULL) {
        Automobile2Fn_003e29f8(&key, 0xad, 0);
        const char* attr = Automobile2Fn_00387e40(node, key.m_pBegin);
        free_fx_string(&key);
        if (attr != NULL) {
            list->m_fScrollAccel = Automobile2Fn_004453a8(Automobile2Fn_004605d0(attr));
        }
    }

    Automobile2Fn_003e29f8(&key, 0xa4, 0);
    node = Automobile2Fn_00387ad0(xmlNode, key.m_pBegin);
    free_fx_string(&key);
    if (node != NULL) {
        Automobile2Fn_003e29f8(&key, 0xad, 0);
        const char* attr = Automobile2Fn_00387e40(node, key.m_pBegin);
        free_fx_string(&key);
        if (attr != NULL) {
            list->m_nLineSpacing = ParseIntStr(attr);
        }
    }

    Automobile2Fn_003e29f8(&key, 0xa5, 0);
    node = Automobile2Fn_00387ad0(xmlNode, key.m_pBegin);
    free_fx_string(&key);
    if (node != NULL) {
        Automobile2Fn_003e29f8(&key, 0xad, 0);
        const char* attr = Automobile2Fn_00387e40(node, key.m_pBegin);
        free_fx_string(&key);
        if (attr != NULL) {
            list->m_nOrientation = ParseIntStr(attr);
        }
    }

    Automobile2Fn_00411d88(list);
    list->m_nRowHeight = static_cast<u8>(static_cast<s32>(Font_GetHeight()));
    FrontendScrollList_RecalculateItemWidths(list);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00156e80);
#endif

#ifdef NON_MATCHING
void FrontendScrollList_GetItemPosition(CFrontendScrollList* list, u32 itemIndex,
                                        u32* outX, u32* outY, u32 lineOffset) {
    itemIndex &= 0xffff;
    lineOffset &= 0xffff;
    s32 orientation = list->m_nOrientation;
    u32 x = 0;
    u32 y = 0;
    if (orientation == 2) {
        x = static_cast<u16>(list->m_x);
        y = (static_cast<s32>(static_cast<f32>(list->m_y + list->m_h) - list->m_fScrollOffset) +
             itemIndex * (static_cast<u32>(list->m_nRowHeight) + list->m_nLineSpacing) +
             lineOffset * static_cast<u32>(list->m_nRowHeight)) & 0xffff;
    } else if (orientation == 3) {
        x = static_cast<u16>(list->m_x);
        y = (static_cast<s32>(static_cast<f32>(list->m_y) + list->m_fScrollOffset) -
             (itemIndex * (static_cast<u32>(list->m_nRowHeight) + list->m_nLineSpacing) +
              lineOffset * static_cast<u32>(list->m_nRowHeight))) & 0xffff;
    } else if (orientation == 0) {
        u32 rowY = static_cast<u16>(list->m_y);
        f32 value = static_cast<f32>(static_cast<s32>(
                        static_cast<f32>(list->m_x + list->m_w) - list->m_fScrollOffset) & 0xffff) +
                    reinterpret_cast<f32*>(list->m_vecItemWidths.m_begin)[itemIndex];
        y = rowY;
        x = static_cast<s32>(value) & 0xffff;
    } else if (orientation == 1) {
        u32 rowY = static_cast<u16>(list->m_y);
        f32 value = static_cast<f32>(static_cast<s32>(
                        static_cast<f32>(list->m_x) + list->m_fScrollOffset) & 0xffff) -
                    reinterpret_cast<f32*>(list->m_vecItemWidths.m_begin)[itemIndex];
        y = rowY;
        x = static_cast<s32>(value) & 0xffff;
    } else if (orientation == 4) {
        x = static_cast<u16>(list->m_x);
        y = (static_cast<s32>(static_cast<f32>(
                 (static_cast<u16>(list->m_y) +
                  itemIndex * (static_cast<u32>(list->m_nRowHeight) + list->m_nLineSpacing) +
                  lineOffset * static_cast<u32>(list->m_nRowHeight)) & 0xffff) +
              list->m_fScrollOffset)) & 0xffff;
    } else {
        *outX = 0;
        *outY = 0;
        return;
    }
    *outX = x;
    *outY = y;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157300);
#endif

#ifdef NON_MATCHING
u16* FrontendScrollList_GetItemText(CFrontendScrollList* list, u32 itemIndex) {
    s32 listType = list->m_nListType;
    if (listType == 1) {
        Automobile2Fn_0028b2c0(0x7fffffff);
        return gUString;
    }
    if (listType > 1) {
        if (listType == 2) {
            Automobile2Fn_0028b2c0(0x7fffffff);
            return gAutomobile2_004FF5C8;
        }
        if (listType == 3) {
            s32 count = 0;
            if (gAutomobile2_0072CB70[0] != 0) {
                u32* entry = gAutomobile2_0072CB70;
                count = 1;
                while (entry += 8, count < 0x14 && *entry != 0) {
                    count++;
                }
            }
            u32 entryIndex = (static_cast<u32>(count) - (itemIndex & 0xffff) - 1) & 0xffff;
            u32* entry = &gAutomobile2_0072CB70[entryIndex * 8];
            Automobile2Fn_003af9b8(entry[0], entry[1], entry[2], entry[3],
                         entry[4], entry[5], entry[6], gAutomobile2_004FF5C8);
            Automobile2Fn_003aff20(gAutomobile2_004FF5C8);
            Automobile2Fn_003afbe0(gAutomobile2_004FF5C8, entry[7]);
            return gAutomobile2_004FF5C8;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001574e0);
#endif

#ifdef NON_MATCHING
u32 FrontendScrollList_GetItemCount(CFrontendScrollList* list) {
    s32 listType = list->m_nListType;
    if (listType < 3) {
        if (listType < 1) {
            return 0;
        }
        return static_cast<u32>(Automobile2Fn_0028b2c0(0x7fffffff)) & 0xffff;
    }
    if (listType == 3) {
        s32 count = 0;
        if (gAutomobile2_0072CB70[0] != 0) {
            u32* entry = gAutomobile2_0072CB70;
            count = 1;
            while (entry += 8, count < 0x14 && *entry != 0) {
                count++;
            }
        }
        return static_cast<u32>(count) & 0xffff;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157628);
#endif

f32 FrontendScrollList_GetItemTextWidth(CFrontendScrollList* list, u16 itemIndex) __asm__("FUN_001576b0");

#ifdef NON_MATCHING
f32 FrontendScrollList_GetItemTextWidth(CFrontendScrollList* list, u16 itemIndex) {
    u16* text = FrontendScrollList_GetItemText(list, itemIndex);
    f32 rect[4];
    Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, rect);
    s32 width = Font_GetStringWidth(text, 0, 0, rect, 1);
    return static_cast<f32>(width);
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001576b0);
#endif

f32 FrontendScrollList_GetTotalWidthUpToItem(CFrontendScrollList* list, u16 itemCount) __asm__("FUN_00157720");

#ifdef NON_MATCHING
f32 FrontendScrollList_GetTotalWidthUpToItem(CFrontendScrollList* list, u16 itemCount) {
    f32 totalWidth = 0.0f;
    for (u16 itemIndex = 0; itemIndex < itemCount; itemIndex++) {
        totalWidth += FrontendScrollList_GetItemTextWidth(list, itemIndex);
        totalWidth += static_cast<f32>(list->m_nLineSpacing);
    }
    return totalWidth;
}
#else
f32 Automobile2Fn_00157720(void* param_1, u16 param_2) {
    u32 uVar1 = 0;
    f32 fVar3 = 0.0f;
    if (param_2 != 0) {
        do {
            f32 fVar2 = FrontendScrollList_GetItemTextWidth(
                static_cast<CFrontendScrollList*>(param_1), static_cast<u16>(uVar1));
            uVar1++;
            fVar3 += fVar2;
            fVar3 += (f32)*(s32*)((u8*)param_1 + 0xf0);
        } while ((s32)uVar1 < (s32)param_2);
    }
    return fVar3;
}
__asm__(".balign 8\n");
#endif

static inline void vec_push_u32(CFrontendWidgetVector* vec, u32 val) {
    u32* cur = vec->m_end;
    if (cur == vec->m_capacity) {
        s32 count = 1;
        s32 old_len = static_cast<s32>(cur - vec->m_begin);
        s32 inc = old_len != 0 ? old_len : count;
        u32 new_bytes = static_cast<u32>(old_len + inc) * 4;
        u32* new_buf;
        if (old_len + inc == 0) {
            new_buf = NULL;
            new_bytes = 0;
        } else if (new_bytes < 0x101) {
            new_buf = static_cast<u32*>(StlPoolAlloc(new_bytes));
        } else {
            new_buf = static_cast<u32*>(AllocMemory(new_bytes));
        }
        if (cur == vec->m_begin) {
            cur = new_buf;
        } else {
            s32 bytes = static_cast<s32>(
                reinterpret_cast<char*>(cur) - reinterpret_cast<char*>(vec->m_begin));
            u32* dst = reinterpret_cast<u32*>(MemMoveBytes(new_buf, vec->m_begin, bytes));
            cur = reinterpret_cast<u32*>(reinterpret_cast<char*>(dst) + bytes);
        }
        for (s32 i = count; i != 0; i--) {
            *cur++ = val;
        }
        free_vec_buf(reinterpret_cast<s32>(vec->m_begin),
                     reinterpret_cast<s32>(vec->m_capacity));
        vec->m_begin = new_buf;
        vec->m_end = cur;
        vec->m_capacity = reinterpret_cast<u32*>(
            reinterpret_cast<char*>(new_buf) + new_bytes);
    } else {
        if (cur != NULL) {
            *cur = val;
        }
        vec->m_end = cur + 1;
    }
}

static inline void vec_push_f32(CFrontendWidgetVector* vec, f32 val) {
    union {
        f32 m_f;
        u32 m_u;
    } bits;
    bits.m_f = val;
    vec_push_u32(vec, bits.m_u);
}

#ifdef NON_MATCHING
void FrontendScrollList_RecalculateItemWidths(CFrontendScrollList* list) {
    Automobile2Fn_00411d88(list);
    list->m_vecItemWidths.m_end = list->m_vecItemWidths.m_begin;
    list->m_nItemCount = FrontendScrollList_GetItemCount(list);
    if (list->m_nItemCount != 0) {
        u32 itemIndex = 0;
        do {
            f32 width = FrontendScrollList_GetTotalWidthUpToItem(list, static_cast<u16>(itemIndex));
            vec_push_f32(&list->m_vecItemWidths, width);
            itemIndex++;
        } while (itemIndex < static_cast<u32>(list->m_nItemCount));
    }
    list->m_vecItemHeights.m_end = list->m_vecItemHeights.m_begin;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157798);
#endif

#ifdef NON_MATCHING
void FrontendScrollList_ProcessScrollInput(CFrontendScrollList* list) {
    bool scrollRight = false;
    bool scrollLeft = false;
    bool scrollUp = false;
    bool scrollDown = false;
    f32 scrollDelta = list->m_fScrollAccel;
    if (gAutomobile2_00487A60 != 0) {
        return;
    }
    const f32 threshold = 5.0f;
    s32 axis = Automobile2Fn_00285858(CPad::GetPad(0));
    if (threshold < static_cast<f32>(axis)) {
        scrollDown = true;
        axis = Automobile2Fn_00285858(CPad::GetPad(0));
        scrollDelta = scrollDelta * 0.028455283f * (static_cast<f32>(axis) - threshold);
    } else {
        axis = Automobile2Fn_00285858(CPad::GetPad(0));
        if (static_cast<f32>(axis) < -5.0f) {
            scrollUp = true;
            axis = Automobile2Fn_00285858(CPad::GetPad(0));
            scrollDelta = scrollDelta * 0.028455283f * (static_cast<f32>(axis) + threshold);
        } else {
            axis = Automobile2Fn_00285700(CPad::GetPad(0));
            if (threshold < static_cast<f32>(axis)) {
                scrollLeft = true;
                axis = Automobile2Fn_00285700(CPad::GetPad(0));
                scrollDelta = scrollDelta * 0.028455283f * (static_cast<f32>(axis) - threshold);
            } else {
                axis = Automobile2Fn_00285700(CPad::GetPad(0));
                if (-5.0f <= static_cast<f32>(axis)) {
                    if (CPad::GetPad(0)->NewState.DPadDown != 0) {
                        scrollDown = true;
                    } else if (CPad::GetPad(0)->NewState.DPadUp != 0) {
                        scrollUp = true;
                        scrollDelta = -scrollDelta;
                    } else if (CPad::GetPad(0)->NewState.DPadLeft != 0) {
                        scrollLeft = true;
                    } else {
                        scrollRight = CPad::GetPad(0)->NewState.DPadRight != 0;
                    }
                } else {
                    scrollRight = true;
                    axis = Automobile2Fn_00285700(CPad::GetPad(0));
                    scrollDelta = scrollDelta * 0.028455283f * (static_cast<f32>(axis) + threshold);
                }
            }
        }
    }
    s32 orientation = list->m_nOrientation;
    if (orientation < 0) {
        return;
    }
    if (orientation < 2) {
        if (!scrollLeft && !scrollRight) {
            return;
        }
    } else {
        if (orientation > 4) {
            return;
        }
        if (!scrollUp && !scrollDown) {
            return;
        }
    }
    list->m_fScrollOffset -= scrollDelta;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157988);
#endif

#ifdef NON_MATCHING
void FrontendScrollList_RecalculateLineCounts(CFrontendScrollList* list) {
    f32 rect[4];
    Automobile2Fn_00411d88(list);
    Rect_Set(
        static_cast<f32>(list->m_x),
        static_cast<f32>(list->m_y),
        static_cast<f32>(list->m_x) + static_cast<f32>(list->m_w),
        static_cast<f32>(list->m_y) + static_cast<f32>(list->m_h),
        rect);
    list->m_vecItemLineCounts.m_end = list->m_vecItemLineCounts.m_begin;
    if (list->m_nItemCount == 0) {
        list->m_nItemCount = FrontendScrollList_GetItemCount(list);
        if (list->m_nItemCount == 0) {
            vec_push_u32(&list->m_vecItemLineCounts, 0);
            return;
        }
    }
    u32 itemIndex = 0;
    if (static_cast<u32>(list->m_nItemCount) != 0) {
        do {
            u16* text = FrontendScrollList_GetItemText(list, static_cast<u16>(itemIndex));
            s32 lineCount = CFont_CountLines(text, static_cast<u32>(list->m_x), rect, 1);
            if (lineCount > 0) {
                lineCount--;
            }
            vec_push_u32(&list->m_vecItemLineCounts, static_cast<u32>(lineCount));
            itemIndex++;
        } while (itemIndex < static_cast<u32>(list->m_nItemCount));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157c28);
#endif

void FrontendScrollList_ClearLineCounts(CFrontendScrollList* list) __asm__("func_00157FB0");

#ifdef NON_MATCHING
void FrontendScrollList_ClearLineCounts(CFrontendScrollList* list) {
    list->m_vecItemLineCounts.m_end = list->m_vecItemLineCounts.m_begin;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_00157FB0);
#endif

// Forward declarations for sound bank functions in this unit
s32 VehicleAudio_GetSample_Model78(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00158de0");
s32 VehicleAudio_GetSample_Model79(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00158eb0");
s32 VehicleAudio_GetSample_158F68(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("func_00158F68");
s32 VehicleAudio_GetSample_Model61(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00159088");
s32 VehicleAudio_GetSample_Model62(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00159200");
s32 VehicleAudio_GetSample_Model7A(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00159378");
s32 VehicleAudio_GetSample_Model2F(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00159450");
s32 VehicleAudio_GetSample_Model2B(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001595c8");
s32 VehicleAudio_GetSample_Model27(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00159740");
s32 VehicleAudio_GetSample_Model33(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_001598b8");
s32 VehicleAudio_GetSample_Model2D(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00159a30");
s32 VehicleAudio_GetSample_Model32(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00159ba8");
s32 VehicleAudio_GetSample_Model2A(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00159d20");
s32 VehicleAudio_GetSample_Model26(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00159e98");
s32 VehicleAudio_GetSample_Model65(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015a010");
s32 VehicleAudio_GetSample_15A188(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("func_0015A188");
s32 VehicleAudio_GetSample_15A2F0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("func_0015A2F0");
s32 VehicleAudio_GetSample_Model77(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015a460");
s32 VehicleAudio_GetSample_Model30(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015a580");
s32 VehicleAudio_GetSample_Model24(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015a6f8");
s32 VehicleAudio_GetSample_Model29(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015a870");
s32 VehicleAudio_GetSample_Model34(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015a9e8");
s32 VehicleAudio_GetSample_Model36(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015ab60");
s32 VehicleAudio_GetSample_Model2E(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015acd8");
s32 VehicleAudio_GetSample_Model31(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015ae50");
s32 VehicleAudio_GetSample_Model25(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015afc8");
s32 VehicleAudio_GetSample_Model35(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015b140");
s32 VehicleAudio_GetSample_Model2C(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015b2b8");
s32 VehicleAudio_GetSample_Model28(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015b430");
#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15B5A8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015b5a8");
#else
s32 VehicleAudio_GetSample_15B5A8(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015b5a8");
#endif
s32 VehicleAudio_GetSample_Model5E(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015b680");
s32 VehicleAudio_GetSample_Model5F(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015b7f8");
#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15B970(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015b970");
#else
s32 VehicleAudio_GetSample_15B970(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015b970");
#endif
s32 VehicleAudio_GetSample_15BA48(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015ba48");
s32 VehicleAudio_GetSample_15BB68(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("func_0015BB68");
s32 VehicleAudio_GetSample_15BCA0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015bca0");
s32 VehicleAudio_GetSample_15BDC0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015bdc0");
s32 VehicleAudio_GetSample_15BEF0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015bef0");
s32 VehicleAudio_GetSample_15C010(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015c010");
s32 VehicleAudio_GetSample_15C148(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015c148");
s32 VehicleAudio_GetSample_15C2B0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015c2b0");
#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C428(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015c428");
#else
s32 VehicleAudio_GetSample_15C428(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015c428");
#endif
#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C4F8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015c4f8");
s32 VehicleAudio_GetSample_15C5C8(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015c5c8");
#else
s32 VehicleAudio_GetSample_15C4F8(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015c4f8");
s32 VehicleAudio_GetSample_15C5C8(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015c5c8");
#endif
s32 VehicleAudio_GetSample_15C698(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015c698");
s32 VehicleAudio_GetSample_15C800(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015c800");
#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C970(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015c970");
s32 VehicleAudio_GetSample_15CA40(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015ca40");
s32 VehicleAudio_GetSample_15CB10(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015cb10");
s32 VehicleAudio_GetSample_15CBF0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015cbf0");
#else
s32 VehicleAudio_GetSample_15C970(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015c970");
s32 VehicleAudio_GetSample_15CA40(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015ca40");
s32 VehicleAudio_GetSample_15CB10(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015cb10");
s32 VehicleAudio_GetSample_15CBF0(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015cbf0");
#endif
s32 VehicleAudio_GetSample_15CC80(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015cc80");
#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15CDD0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015cdd0");
#else
s32 VehicleAudio_GetSample_15CDD0(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015cdd0");
#endif
s32 VehicleAudio_GetSample_15CEA0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015cea0");
s32 VehicleAudio_GetSample_15D018(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015d018");
#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15D1A0(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015d1a0");
s32 VehicleAudio_GetSample_15D270(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015d270");
#else
s32 VehicleAudio_GetSample_15D1A0(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015d1a0");
s32 VehicleAudio_GetSample_15D270(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015d270");
#endif
s32 VehicleAudio_GetSample_15D340(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("func_0015D340");
#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15D428(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015d428");
#else
s32 VehicleAudio_GetSample_15D428(void* param_1, s32 param_2, u16 param_3) __asm__("FUN_0015d428");
#endif
s32 VehicleAudio_GetSample_Model19(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015d510");
s32 VehicleAudio_GetSample_Model15(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015d688");
s32 VehicleAudio_GetSample_Model11(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015d7e8");
s32 VehicleAudio_GetSample_Model20(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015d960");
s32 VehicleAudio_GetSample_Model18(void* unused, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_0015dad8");

s32 VehicleAudio_GetSampleForModel(void* unusedContext, CAutomobile* vehicle, u16 sampleType) __asm__("FUN_00157fc0");

#ifdef NON_MATCHING
s32 VehicleAudio_GetSampleForModel(void* unusedContext, CAutomobile* vehicle, u16 sampleType) {
    s32 vehicleArg = reinterpret_cast<s32>(vehicle);
    switch (vehicle->m_nModelIndex) {
    case 0xd: return VehicleAudio_GetSample_15CC80(unusedContext, vehicle, sampleType);
    case 0xe: return Automobile2Fn_00164d78(unusedContext, vehicleArg, sampleType);
    case 0x10: return Automobile2Fn_0015e3a8(unusedContext, vehicleArg, sampleType);
    case 0x11: return VehicleAudio_GetSample_Model11(unusedContext, vehicle, sampleType);
    case 0x12: return Automobile2Fn_0015f608(unusedContext, vehicleArg, sampleType);
    case 0x13: return Automobile2Fn_0015eed8(unusedContext, vehicleArg, sampleType);
    case 0x14: return Automobile2Fn_0015e230(unusedContext, vehicleArg, sampleType);
    case 0x15: return VehicleAudio_GetSample_Model15(unusedContext, vehicle, sampleType);
    case 0x16: return Automobile2Fn_0015f490(unusedContext, vehicleArg, sampleType);
    case 0x17: return Automobile2Fn_0015ed60(unusedContext, vehicleArg, sampleType);
    case 0x18: return VehicleAudio_GetSample_Model18(unusedContext, vehicle, sampleType);
    case 0x19: return VehicleAudio_GetSample_Model19(unusedContext, vehicle, sampleType);
    case 0x1a: return Automobile2Fn_0015f318(unusedContext, vehicleArg, sampleType);
    case 0x1b: return Automobile2Fn_0015ea70(unusedContext, vehicleArg, sampleType);
    case 0x1c: return Automobile2Fn_0015dc50(unusedContext, vehicleArg, sampleType);
    case 0x1d: return Automobile2Fn_0015df40(unusedContext, vehicleArg, sampleType);
    case 0x1e: return Automobile2Fn_0015ddc8(unusedContext, vehicleArg, sampleType);
    case 0x1f: return Automobile2Fn_0015e0b8(unusedContext, vehicleArg, sampleType);
    case 0x20: return VehicleAudio_GetSample_Model20(unusedContext, vehicle, sampleType);
    case 0x21: return Automobile2Fn_0015f028(unusedContext, vehicleArg, sampleType);
    case 0x22: return Automobile2Fn_0015f1a0(unusedContext, vehicleArg, sampleType);
    case 0x23: return Automobile2Fn_0015ebe8(unusedContext, vehicleArg, sampleType);
    case 0x24: return VehicleAudio_GetSample_Model24(unusedContext, vehicle, sampleType);
    case 0x25: return VehicleAudio_GetSample_Model25(unusedContext, vehicle, sampleType);
    case 0x26: return VehicleAudio_GetSample_Model26(unusedContext, vehicle, sampleType);
    case 0x27: return VehicleAudio_GetSample_Model27(unusedContext, vehicle, sampleType);
    case 0x28: return VehicleAudio_GetSample_Model28(unusedContext, vehicle, sampleType);
    case 0x29: return VehicleAudio_GetSample_Model29(unusedContext, vehicle, sampleType);
    case 0x2a: return VehicleAudio_GetSample_Model2A(unusedContext, vehicle, sampleType);
    case 0x2b: return VehicleAudio_GetSample_Model2B(unusedContext, vehicle, sampleType);
    case 0x2c: return VehicleAudio_GetSample_Model2C(unusedContext, vehicle, sampleType);
    case 0x2d: return VehicleAudio_GetSample_Model2D(unusedContext, vehicle, sampleType);
    case 0x2e: return VehicleAudio_GetSample_Model2E(unusedContext, vehicle, sampleType);
    case 0x2f: return VehicleAudio_GetSample_Model2F(unusedContext, vehicle, sampleType);
    case 0x30: return VehicleAudio_GetSample_Model30(unusedContext, vehicle, sampleType);
    case 0x31: return VehicleAudio_GetSample_Model31(unusedContext, vehicle, sampleType);
    case 0x32: return VehicleAudio_GetSample_Model32(unusedContext, vehicle, sampleType);
    case 0x33: return VehicleAudio_GetSample_Model33(unusedContext, vehicle, sampleType);
    case 0x34: return VehicleAudio_GetSample_Model34(unusedContext, vehicle, sampleType);
    case 0x35: return VehicleAudio_GetSample_Model35(unusedContext, vehicle, sampleType);
    case 0x36: return VehicleAudio_GetSample_Model36(unusedContext, vehicle, sampleType);
    case 0x37: return Automobile2Fn_00165c00(unusedContext, vehicleArg, sampleType);
    case 0x38: return Automobile2Fn_00164c00(unusedContext, vehicleArg, sampleType);
    case 0x39: return Automobile2Fn_00163d60(unusedContext, vehicleArg, sampleType);
    case 0x3a: return Automobile2Fn_001667c0(unusedContext, vehicleArg, sampleType);
    case 0x3b: return Automobile2Fn_00165620(unusedContext, vehicleArg, sampleType);
    case 0x3c: return Automobile2Fn_001647a8(unusedContext, vehicleArg, sampleType);
    case 0x3d: return Automobile2Fn_00163a70(unusedContext, vehicleArg, sampleType);
    case 0x3e: return Automobile2Fn_001664d0(unusedContext, vehicleArg, sampleType);
    case 0x3f: return Automobile2Fn_001654a8(unusedContext, vehicleArg, sampleType);
    case 0x40: return Automobile2Fn_00164050(unusedContext, vehicleArg, sampleType);
    case 0x41: return Automobile2Fn_00165910(unusedContext, vehicleArg, sampleType);
    case 0x42: return Automobile2Fn_00163780(unusedContext, vehicleArg, sampleType);
    case 0x43: return Automobile2Fn_00164ef0(unusedContext, vehicleArg, sampleType);
    case 0x44: return Automobile2Fn_00165d78(unusedContext, vehicleArg, sampleType);
    case 0x45: return Automobile2Fn_001638f8(unusedContext, vehicleArg, sampleType);
    case 0x46: return Automobile2Fn_00165330(unusedContext, vehicleArg, sampleType);
    case 0x47: return Automobile2Fn_001644b8(unusedContext, vehicleArg, sampleType);
    case 0x48: return Automobile2Fn_001661e0(unusedContext, vehicleArg, sampleType);
    case 0x49: return Automobile2Fn_001641c8(unusedContext, vehicleArg, sampleType);
    case 0x4a: return Automobile2Fn_00165a88(unusedContext, vehicleArg, sampleType);
    case 0x4b: return Automobile2Fn_00165068(unusedContext, vehicleArg, sampleType);
    case 0x4d: return Automobile2Fn_00163ed8(unusedContext, vehicleArg, sampleType);
    case 0x4e: return Automobile2Fn_00165798(unusedContext, vehicleArg, sampleType);
    case 0x50: return Automobile2Fn_00166358(unusedContext, vehicleArg, sampleType);
    case 0x51: return Automobile2Fn_001651e0(unusedContext, vehicleArg, sampleType);
    case 0x52: return Automobile2Fn_00164340(unusedContext, vehicleArg, sampleType);
    case 0x53: return Automobile2Fn_00166068(unusedContext, vehicleArg, sampleType);
    case 0x54: return Automobile2Fn_00164a98(unusedContext, vehicleArg, sampleType);
    case 0x55: return Automobile2Fn_00166648(unusedContext, vehicleArg, sampleType);
    case 0x56: return Automobile2Fn_00164920(unusedContext, vehicleArg, sampleType);
    case 0x57: return Automobile2Fn_00163be8(unusedContext, vehicleArg, sampleType);
    case 0x58: return Automobile2Fn_0015fae0(unusedContext, vehicleArg, sampleType);
    case 0x59: return Automobile2Fn_0015fc58(unusedContext, vehicleArg, sampleType);
    case 0x5a: return Automobile2Fn_0015fea0(unusedContext, vehicleArg, sampleType);
    case 0x5b: return Automobile2Fn_00160018(unusedContext, vehicleArg, sampleType);
    case 0x5c: return VehicleAudio_GetSample_15C148(unusedContext, vehicle, sampleType);
    case 0x5d: return VehicleAudio_GetSample_15C2B0(unusedContext, vehicle, sampleType);
    case 0x5e: return VehicleAudio_GetSample_Model5E(unusedContext, vehicle, sampleType);
    case 0x5f: return VehicleAudio_GetSample_Model5F(unusedContext, vehicle, sampleType);
    case 0x61: return VehicleAudio_GetSample_Model61(unusedContext, vehicle, sampleType);
    case 0x62: return VehicleAudio_GetSample_Model62(unusedContext, vehicle, sampleType);
    case 0x63: return Automobile2Fn_00160f28(unusedContext, vehicleArg, sampleType);
    case 0x64: return Automobile2Fn_001610a0(unusedContext, vehicleArg, sampleType);
    case 0x65: return VehicleAudio_GetSample_Model65(unusedContext, vehicle, sampleType);
    case 0x67: return Automobile2Fn_00160268(unusedContext, vehicleArg, sampleType);
    case 0x68: return Automobile2Fn_001603e0(unusedContext, vehicleArg, sampleType);
    case 0x6a: return Automobile2Fn_0015e698(unusedContext, vehicleArg, sampleType);
    case 0x6b: return Automobile2Fn_0015e520(unusedContext, vehicleArg, sampleType);
    case 0x6d: return VehicleAudio_GetSample_15C698(unusedContext, vehicle, sampleType);
    case 0x6e: return VehicleAudio_GetSample_15C800(unusedContext, vehicle, sampleType);
    case 0x6f: return VehicleAudio_GetSample_15CEA0(unusedContext, vehicle, sampleType);
    case 0x70: return VehicleAudio_GetSample_15D018(unusedContext, vehicle, sampleType);
    case 0x71: return Automobile2Fn_00160610(unusedContext, vehicleArg, sampleType);
    case 0x72: return Automobile2Fn_00160788(unusedContext, vehicleArg, sampleType);
    case 0x77: return VehicleAudio_GetSample_Model77(unusedContext, vehicle, sampleType);
    case 0x78: return VehicleAudio_GetSample_Model78(unusedContext, vehicle, sampleType);
    case 0x79: return VehicleAudio_GetSample_Model79(unusedContext, vehicle, sampleType);
    case 0x7a: return VehicleAudio_GetSample_Model7A(unusedContext, vehicle, sampleType);
    case 0x7c: return VehicleAudio_GetSample_15CDD0(unusedContext, vehicle, sampleType);
    case 0x80: return VehicleAudio_GetSample_15C5C8(unusedContext, vehicle, sampleType);
    case 0x87: return Automobile2Fn_0015f868(unusedContext, vehicleArg, sampleType);
    case 0x8a: return Automobile2Fn_0015fdd0(unusedContext, vehicleArg, sampleType);
    case 0x8e: return Automobile2Fn_00160198(unusedContext, vehicleArg, sampleType);
    case 0x8f: return Automobile2Fn_00160540(unusedContext, vehicleArg, sampleType);
    case 0x92: return Automobile2Fn_00160be0(unusedContext, vehicleArg, sampleType);
    case 0x93: return Automobile2Fn_00160b10(unusedContext, vehicleArg, sampleType);
    case 0x94: return Automobile2Fn_00160d80(unusedContext, vehicleArg, sampleType);
    case 0x95: return Automobile2Fn_00160cb0(unusedContext, vehicleArg, sampleType);
    case 0x99: return Automobile2Fn_00162358(unusedContext, vehicleArg, sampleType);
    case 0x2710: return Automobile2Fn_00163058(unusedContext, vehicleArg, sampleType);
    case 0x2711: return Automobile2Fn_00163208(unusedContext, vehicleArg, sampleType);
    case 0x2712: return Automobile2Fn_001633b0(unusedContext, vehicleArg, sampleType);
    case 0x2713: return Automobile2Fn_00163548(unusedContext, vehicleArg, sampleType);
    case 0x2714: return Automobile2Fn_00162a28(unusedContext, vehicleArg, sampleType);
    case 0x2715: return Automobile2Fn_00162bc0(unusedContext, vehicleArg, sampleType);
    case 0x2716: return Automobile2Fn_00162d68(unusedContext, vehicleArg, sampleType);
    case 0x2717: return Automobile2Fn_00162ef8(unusedContext, vehicleArg, sampleType);
    case 0x2718: return Automobile2Fn_00162438(unusedContext, vehicleArg, sampleType);
    case 0x2719: return Automobile2Fn_001625e0(unusedContext, vehicleArg, sampleType);
    case 0x271a: return Automobile2Fn_00162760(unusedContext, vehicleArg, sampleType);
    case 0x271b: return Automobile2Fn_001628e0(unusedContext, vehicleArg, sampleType);
    case 0x271c: return Automobile2Fn_00161218(unusedContext, vehicleArg, sampleType);
    case 0x271d: return Automobile2Fn_00161270(unusedContext, vehicleArg, sampleType);
    case 0x271e: return Automobile2Fn_001612c8(unusedContext, vehicleArg, sampleType);
    case 0x271f: return Automobile2Fn_00161320(unusedContext, vehicleArg, sampleType);
    case 0x2720: return Automobile2Fn_00166938(unusedContext, vehicleArg, sampleType);
    default: return gSfxSampleCount + 0x1752;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00157fc0);
#endif

#define SFX_LOOKUP(soundId, flags) \
    Automobile2Fn_001c87d8(AudioManager, &out, (void*)(param_2 + 0x6bc), (soundId), (flags)); break

#define VEHICLE_SFX_LOOKUP(sampleId, flags) \
    Automobile2Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSkidmarkBloody[0], (sampleId), (flags)); break

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model78(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_SFX_LOOKUP(299, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x128, 3);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x125, 3);
    case 0x9f: VEHICLE_SFX_LOOKUP(0x12e, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile2Fn_00158de0(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(299, 3);
    case 0x89: SFX_LOOKUP(0x128, 3);
    case 0x8f: SFX_LOOKUP(0x125, 3);
    case 0x9f: SFX_LOOKUP(0x12e, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model79(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_SFX_LOOKUP(0x136, 2);
    case 0x89: VEHICLE_SFX_LOOKUP(0x133, 3);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x131, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile2Fn_00158eb0(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x136, 2);
    case 0x89: SFX_LOOKUP(0x133, 3);
    case 0x8f: SFX_LOOKUP(0x131, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_158F68(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x6d: VEHICLE_SFX_LOOKUP(0x16d, 2);
    case 0x73: VEHICLE_SFX_LOOKUP(0x186, 6);
    case 0x76: VEHICLE_SFX_LOOKUP(0x17d, 3);
    case 0x86: VEHICLE_SFX_LOOKUP(0x172, 6);
    case 0x89: VEHICLE_SFX_LOOKUP(0x17a, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x178, 2);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x16f, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_00158F68);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model61(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_SFX_LOOKUP(0x14b, 2);
    case 0x7a: VEHICLE_SFX_LOOKUP(0x14d, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x145, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x141, 2);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x13f, 2);
    case 0x91: VEHICLE_SFX_LOOKUP(0x143, 2);
    case 0x9a: VEHICLE_SFX_LOOKUP(0x150, 1);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x138, 3);
    case 0x9c: VEHICLE_SFX_LOOKUP(0x13b, 4);
    case 0x9e: VEHICLE_SFX_LOOKUP(0x148, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159088);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model62(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_SFX_LOOKUP(0x164, 2);
    case 0x7a: VEHICLE_SFX_LOOKUP(0x166, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x15e, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x15a, 2);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x158, 2);
    case 0x91: VEHICLE_SFX_LOOKUP(0x15c, 2);
    case 0x9a: VEHICLE_SFX_LOOKUP(0x16b, 1);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x151, 3);
    case 0x9c: VEHICLE_SFX_LOOKUP(0x154, 4);
    case 0x9e: VEHICLE_SFX_LOOKUP(0x161, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159200);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model7A(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_SFX_LOOKUP(0x191, 2);
    case 0x89: VEHICLE_SFX_LOOKUP(0x18e, 3);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x18c, 2);
    case 0x9f: VEHICLE_SFX_LOOKUP(0x193, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 Automobile2Fn_00159378(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x191, 2);
    case 0x89: SFX_LOOKUP(0x18e, 3);
    case 0x8f: SFX_LOOKUP(0x18c, 2);
    case 0x9f: SFX_LOOKUP(0x193, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2F(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_SFX_LOOKUP(0x1a8, 2);
    case 0x7a: VEHICLE_SFX_LOOKUP(0x1aa, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x1a2, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x19e, 2);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x19c, 2);
    case 0x91: VEHICLE_SFX_LOOKUP(0x1a0, 2);
    case 0x9a: VEHICLE_SFX_LOOKUP(0x1ad, 1);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x195, 3);
    case 0x9c: VEHICLE_SFX_LOOKUP(0x198, 4);
    case 0x9e: VEHICLE_SFX_LOOKUP(0x1a5, 3);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159450);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2B(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_SFX_LOOKUP(0x1c0, 2);
    case 0x7a: VEHICLE_SFX_LOOKUP(0x1c2, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x1bb, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x1b7, 2);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x1b5, 2);
    case 0x91: VEHICLE_SFX_LOOKUP(0x1b9, 2);
    case 0x9a: VEHICLE_SFX_LOOKUP(0x1c5, 1);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x1ae, 3);
    case 0x9c: VEHICLE_SFX_LOOKUP(0x1b1, 4);
    case 0x9e: VEHICLE_SFX_LOOKUP(0x1be, 2);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001595c8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model27(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_SFX_LOOKUP(0x1d9, 2);
    case 0x7a: VEHICLE_SFX_LOOKUP(0x1db, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x1d3, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x1cf, 2);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x1cd, 2);
    case 0x91: VEHICLE_SFX_LOOKUP(0x1d1, 2);
    case 0x9a: VEHICLE_SFX_LOOKUP(0x1de, 1);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x1c6, 3);
    case 0x9c: VEHICLE_SFX_LOOKUP(0x1c9, 4);
    case 0x9e: VEHICLE_SFX_LOOKUP(0x1d6, 3);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159740);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model33(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_SFX_LOOKUP(0x1f1, 2);
    case 0x7a: VEHICLE_SFX_LOOKUP(499, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x1ec, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x1e8, 2);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x1e6, 2);
    case 0x91: VEHICLE_SFX_LOOKUP(0x1ea, 2);
    case 0x9a: VEHICLE_SFX_LOOKUP(0x1f6, 1);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x1df, 3);
    case 0x9c: VEHICLE_SFX_LOOKUP(0x1e2, 4);
    case 0x9e: VEHICLE_SFX_LOOKUP(0x1ef, 2);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_001598b8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2D(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_SFX_LOOKUP(0x20a, 2);
    case 0x7a: VEHICLE_SFX_LOOKUP(0x20c, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x204, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x200, 2);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x1fe, 2);
    case 0x91: VEHICLE_SFX_LOOKUP(0x202, 2);
    case 0x9a: VEHICLE_SFX_LOOKUP(0x20f, 1);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x1f7, 3);
    case 0x9c: VEHICLE_SFX_LOOKUP(0x1fa, 4);
    case 0x9e: VEHICLE_SFX_LOOKUP(0x207, 3);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159a30);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model32(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_SFX_LOOKUP(0x222, 2);
    case 0x7a: VEHICLE_SFX_LOOKUP(0x224, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x21d, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x219, 2);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x217, 2);
    case 0x91: VEHICLE_SFX_LOOKUP(0x21b, 2);
    case 0x9a: VEHICLE_SFX_LOOKUP(0x227, 1);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x210, 3);
    case 0x9c: VEHICLE_SFX_LOOKUP(0x213, 4);
    case 0x9e: VEHICLE_SFX_LOOKUP(0x220, 2);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159ba8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2A(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_SFX_LOOKUP(0x23b, 2);
    case 0x7a: VEHICLE_SFX_LOOKUP(0x23d, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x235, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x231, 2);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x22f, 2);
    case 0x91: VEHICLE_SFX_LOOKUP(0x233, 2);
    case 0x9a: VEHICLE_SFX_LOOKUP(0x240, 1);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x228, 3);
    case 0x9c: VEHICLE_SFX_LOOKUP(0x22b, 4);
    case 0x9e: VEHICLE_SFX_LOOKUP(0x238, 3);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159d20);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model26(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_SFX_LOOKUP(0x253, 2);
    case 0x7a: VEHICLE_SFX_LOOKUP(0x255, 3);
    case 0x89: VEHICLE_SFX_LOOKUP(0x24e, 3);
    case 0x8d: VEHICLE_SFX_LOOKUP(0x24a, 2);
    case 0x8f: VEHICLE_SFX_LOOKUP(0x248, 2);
    case 0x91: VEHICLE_SFX_LOOKUP(0x24c, 2);
    case 0x9a: VEHICLE_SFX_LOOKUP(600, 1);
    case 0x9b: VEHICLE_SFX_LOOKUP(0x241, 3);
    case 0x9c: VEHICLE_SFX_LOOKUP(0x244, 4);
    case 0x9e: VEHICLE_SFX_LOOKUP(0x251, 2);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_00159e98);
#endif

#define MODEL_SFX_LOOKUP(soundId, flags) \
    Automobile2Fn_001c87d8(AudioManager, &out, &vehicle->m_aWheelSkidmarkBloody[0], (soundId), (flags)); break

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model65(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x26e, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x270, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x268, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x264, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x261, 3);
    case 0x91: MODEL_SFX_LOOKUP(0x266, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x273, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x259, 4);
    case 0x9c: MODEL_SFX_LOOKUP(0x25d, 4);
    case 0x9e: MODEL_SFX_LOOKUP(0x26b, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a010);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15A188(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x286, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x288, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x280, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x27c, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x27a, 2);
    case 0x91: MODEL_SFX_LOOKUP(0x27e, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x28b, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x274, 3);
    case 0x9c: MODEL_SFX_LOOKUP(0x277, 3);
    case 0x9e: MODEL_SFX_LOOKUP(0x283, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015A188);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15A2F0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x29c, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x29e, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x299, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x295, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x293, 2);
    case 0x91: MODEL_SFX_LOOKUP(0x297, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x2a1, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x28c, 3);
    case 0x9c: MODEL_SFX_LOOKUP(0x28f, 4);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015A2F0);
#endif
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015A450);

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model77(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x6d: MODEL_SFX_LOOKUP(0x2ba, 2);
    case 0x73: MODEL_SFX_LOOKUP(0x2cc, 6);
    case 0x89: MODEL_SFX_LOOKUP(0x2c7, 2);
    case 0x8d: MODEL_SFX_LOOKUP(0x2c5, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x2bf, 6);
    case 0x9b: MODEL_SFX_LOOKUP(700, 3);
    case 0x9e: MODEL_SFX_LOOKUP(0x2c9, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a460);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model30(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x2e5, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x2e7, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x2df, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x2db, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x2d9, 2);
    case 0x91: MODEL_SFX_LOOKUP(0x2dd, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x2ea, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x2d2, 3);
    case 0x9c: MODEL_SFX_LOOKUP(0x2d5, 4);
    case 0x9e: MODEL_SFX_LOOKUP(0x2e2, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a580);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model24(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x2fe, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x300, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x2f8, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x2f4, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x2f2, 2);
    case 0x91: MODEL_SFX_LOOKUP(0x2f6, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x303, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x2eb, 3);
    case 0x9c: MODEL_SFX_LOOKUP(0x2ee, 4);
    case 0x9e: MODEL_SFX_LOOKUP(0x2fb, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a6f8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model29(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x317, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x319, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x311, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x30d, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x30b, 2);
    case 0x91: MODEL_SFX_LOOKUP(0x30f, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x31c, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x304, 3);
    case 0x9c: MODEL_SFX_LOOKUP(0x307, 4);
    case 0x9e: MODEL_SFX_LOOKUP(0x314, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a870);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model34(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x330, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x332, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x32a, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x326, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x324, 2);
    case 0x91: MODEL_SFX_LOOKUP(0x328, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x335, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x31d, 3);
    case 0x9c: MODEL_SFX_LOOKUP(800, 4);
    case 0x9e: MODEL_SFX_LOOKUP(0x32d, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015a9e8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model36(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x348, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x34a, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x342, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x33e, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x33c, 2);
    case 0x91: MODEL_SFX_LOOKUP(0x340, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x34d, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x336, 2);
    case 0x9c: MODEL_SFX_LOOKUP(0x338, 4);
    case 0x9e: MODEL_SFX_LOOKUP(0x345, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015ab60);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2E(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x361, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x363, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x35b, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x357, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x355, 2);
    case 0x91: MODEL_SFX_LOOKUP(0x359, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x366, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x34e, 3);
    case 0x9c: MODEL_SFX_LOOKUP(0x351, 4);
    case 0x9e: MODEL_SFX_LOOKUP(0x35e, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015acd8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model31(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x37a, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x37c, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x374, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x370, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x36e, 2);
    case 0x91: MODEL_SFX_LOOKUP(0x372, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x37f, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x367, 3);
    case 0x9c: MODEL_SFX_LOOKUP(0x36a, 4);
    case 0x9e: MODEL_SFX_LOOKUP(0x377, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015ae50);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model25(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 out;
    switch (sampleType) {
    case 0x76: MODEL_SFX_LOOKUP(0x393, 2);
    case 0x7a: MODEL_SFX_LOOKUP(0x395, 3);
    case 0x89: MODEL_SFX_LOOKUP(0x38d, 3);
    case 0x8d: MODEL_SFX_LOOKUP(0x389, 2);
    case 0x8f: MODEL_SFX_LOOKUP(0x387, 2);
    case 0x91: MODEL_SFX_LOOKUP(0x38b, 2);
    case 0x9a: MODEL_SFX_LOOKUP(0x398, 1);
    case 0x9b: MODEL_SFX_LOOKUP(0x380, 3);
    case 0x9c: MODEL_SFX_LOOKUP(899, 4);
    case 0x9e: MODEL_SFX_LOOKUP(0x390, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015afc8);
#endif

#undef MODEL_SFX_LOOKUP

#define VEHICLE_MODEL_SFX_LOOKUP(soundId, flags) \
    Automobile2Fn_001c87d8(AudioManager, &sample, &vehicle->m_aWheelSkidmarkBloody[0], (soundId), (flags)); break

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model35(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x3ac, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x3ae, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x3a6, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x3a2, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x3a0, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x3a4, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x3b1, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x399, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x39c, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x3a9, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b140);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model2C(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x3c5, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x3c7, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x3bf, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x3bb, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x3b9, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x3bd, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x3ca, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x3b2, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x3b5, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x3c2, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b2b8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model28(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x3de, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x3e0, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x3d8, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x3d4, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x3d2, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x3d6, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x3e3, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x3cb, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x3ce, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x3db, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b430);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15B5A8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x3ea, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x3e7, 3);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x3e4, 3);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x3ed, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15B5A8(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x3ea, 3);
    case 0x89: SFX_LOOKUP(999, 3);
    case 0x8f: SFX_LOOKUP(0x3e4, 3);
    case 0x9f: SFX_LOOKUP(0x3ed, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015B678);

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model5E(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x41b, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x41d, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x414, 4);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x410, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x40e, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x412, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x420, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x407, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x40a, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x418, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b680);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model5F(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x434, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x436, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x42e, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x42a, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x428, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x42c, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x439, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x421, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x424, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x431, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015b7f8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15B970(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x440, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x43d, 3);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x43a, 3);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x443, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15B970(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x440, 3);
    case 0x89: SFX_LOOKUP(0x43d, 3);
    case 0x8f: SFX_LOOKUP(0x43a, 3);
    case 0x9f: SFX_LOOKUP(0x443, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015BA40);

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15BA48(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x6d: VEHICLE_MODEL_SFX_LOOKUP(0x452, 2);
    case 0x73: VEHICLE_MODEL_SFX_LOOKUP(0x465, 6);
    case 0x86: VEHICLE_MODEL_SFX_LOOKUP(0x457, 6);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x45f, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x45d, 2);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x454, 3);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x462, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015ba48);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15BB68(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x6d: VEHICLE_MODEL_SFX_LOOKUP(0x46b, 1);
    case 0x73: VEHICLE_MODEL_SFX_LOOKUP(0x47f, 6);
    case 0x86: VEHICLE_MODEL_SFX_LOOKUP(0x470, 6);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x478, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x476, 2);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x46d, 3);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x47b, 4);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015BB68);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15BCA0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x6d: VEHICLE_MODEL_SFX_LOOKUP(0x485, 2);
    case 0x73: VEHICLE_MODEL_SFX_LOOKUP(0x497, 6);
    case 0x86: VEHICLE_MODEL_SFX_LOOKUP(0x48a, 6);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x492, 2);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x490, 2);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x487, 3);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x494, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015bca0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15BDC0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x6d: VEHICLE_MODEL_SFX_LOOKUP(0x49d, 2);
    case 0x73: VEHICLE_MODEL_SFX_LOOKUP(0x4b0, 7);
    case 0x86: VEHICLE_MODEL_SFX_LOOKUP(0x4a2, 6);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x4aa, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x4a8, 2);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x49f, 3);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x4ad, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015bdc0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15BEF0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x6d: VEHICLE_MODEL_SFX_LOOKUP(0x4b7, 2);
    case 0x73: VEHICLE_MODEL_SFX_LOOKUP(0x4ca, 6);
    case 0x86: VEHICLE_MODEL_SFX_LOOKUP(0x4bc, 6);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x4c4, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x4c2, 2);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x4b9, 3);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x4c7, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015bef0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C010(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x6d: VEHICLE_MODEL_SFX_LOOKUP(0x4d0, 2);
    case 0x73: VEHICLE_MODEL_SFX_LOOKUP(0x4e3, 6);
    case 0x86: VEHICLE_MODEL_SFX_LOOKUP(0x4d5, 6);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x4dd, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x4db, 2);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x4d2, 3);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x4e0, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c010);
#endif
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015C130);

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C148(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x515, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x517, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x510, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x50c, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x509, 3);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x50e, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x51a, 2);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x501, 4);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x505, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x513, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c148);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C2B0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x530, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x532, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x52a, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x525, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x523, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x527, 3);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x535, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x51c, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x51f, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x52d, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c2b0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C428(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x53c, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x539, 3);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x536, 3);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x53f, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15C428(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x53c, 3);
    case 0x89: SFX_LOOKUP(0x539, 3);
    case 0x8f: SFX_LOOKUP(0x536, 3);
    case 0x9f: SFX_LOOKUP(0x53f, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C4F8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x548, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x545, 3);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x542, 3);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x54b, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15C4F8(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x548, 3);
    case 0x89: SFX_LOOKUP(0x545, 3);
    case 0x8f: SFX_LOOKUP(0x542, 3);
    case 0x9f: SFX_LOOKUP(0x54b, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C5C8(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x598, 2);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x550, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x54e, 2);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x59a, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15C5C8(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x598, 2);
    case 0x89: SFX_LOOKUP(0x550, 2);
    case 0x8f: SFX_LOOKUP(0x54e, 2);
    case 0x9f: SFX_LOOKUP(0x59a, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C698(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x564, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x566, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x55e, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x55a, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x557, 3);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x55c, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x569, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x552, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x555, 2);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x561, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c698);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C800(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x57a, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x57c, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x574, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x570, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x56e, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x572, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x57f, 1);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x56a, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x577, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015c800);
#endif
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015C960);

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15C970(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x5a2, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x59f, 3);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x59c, 3);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x5a5, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15C970(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x5a2, 3);
    case 0x89: SFX_LOOKUP(0x59f, 3);
    case 0x8f: SFX_LOOKUP(0x59c, 3);
    case 0x9f: SFX_LOOKUP(0x5a5, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15CA40(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x5ae, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x5ab, 3);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x5a8, 3);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x5b1, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15CA40(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x5ae, 3);
    case 0x89: SFX_LOOKUP(0x5ab, 3);
    case 0x8f: SFX_LOOKUP(0x5a8, 3);
    case 0x9f: SFX_LOOKUP(0x5b1, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15CB10(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x5ba, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x5b7, 3);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x5b4, 3);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x5bd, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15CB10(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x5ba, 3);
    case 0x89: SFX_LOOKUP(0x5b7, 3);
    case 0x8f: SFX_LOOKUP(0x5b4, 3);
    case 0x9f: SFX_LOOKUP(0x5bd, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015CBE0);

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15CBF0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x73: VEHICLE_MODEL_SFX_LOOKUP(0x5d6, 5);
    case 0x8c: VEHICLE_MODEL_SFX_LOOKUP(0x5db, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15CBF0(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x73: SFX_LOOKUP(0x5d6, 5);
    case 0x8c: SFX_LOOKUP(0x5db, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015CC78);

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15CC80(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x642, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x644, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x63c, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x637, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x635, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x639, 3);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x647, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x632, 3);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x63f, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015cc80);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15CDD0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x64c, 2);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x64a, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x648, 2);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x64e, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15CDD0(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x64c, 2);
    case 0x89: SFX_LOOKUP(0x64a, 2);
    case 0x8f: SFX_LOOKUP(0x648, 2);
    case 0x9f: SFX_LOOKUP(0x64e, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15CEA0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x663, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x665, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x65d, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x659, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x657, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x65b, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x668, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x650, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x653, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x660, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015cea0);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15D018(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x67e, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x680, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x678, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x674, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x671, 3);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x676, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x683, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x669, 4);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x66d, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x67b, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d018);
#endif
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015D190);

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15D1A0(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x6a2, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x69f, 3);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x69c, 3);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x6a5, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15D1A0(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x6a2, 3);
    case 0x89: SFX_LOOKUP(0x69f, 3);
    case 0x8f: SFX_LOOKUP(0x69c, 3);
    case 0x9f: SFX_LOOKUP(0x6a5, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15D270(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x6ae, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x6ab, 3);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x6a8, 3);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x6b1, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15D270(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x77: SFX_LOOKUP(0x6ae, 3);
    case 0x89: SFX_LOOKUP(0x6ab, 3);
    case 0x8f: SFX_LOOKUP(0x6a8, 3);
    case 0x9f: SFX_LOOKUP(0x6b1, 3);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15D340(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x6bb, 2);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x6b6, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x6b4, 2);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x6b8, 3);
    case 0x9f: VEHICLE_MODEL_SFX_LOOKUP(0x6bd, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile2", func_0015D340);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_15D428(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x73: VEHICLE_MODEL_SFX_LOOKUP(0x6c7, 6);
    case 0x77: VEHICLE_MODEL_SFX_LOOKUP(0x6c2, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x6bf, 3);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x6c5, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return sample;
}
#else
s32 VehicleAudio_GetSample_15D428(void* param_1, s32 param_2, u16 param_3) {
    s32 out;
    switch (param_3) {
    case 0x73: SFX_LOOKUP(0x6c7, 6);
    case 0x77: SFX_LOOKUP(0x6c2, 3);
    case 0x89: SFX_LOOKUP(0x6bf, 3);
    case 0x9a: SFX_LOOKUP(0x6c5, 2);
    default: return Automobile2Fn_001c2d08(AudioManager);
    }
    return out;
}
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model19(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x6e0, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x6e2, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x6da, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x6d6, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x6d4, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x6d8, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x6e5, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x6cd, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x6d0, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x6dd, 3);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d510);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model15(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x6f6, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x6f8, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x6f3, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x6ef, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x6ed, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x6f1, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x6fb, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x6e6, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x6e9, 4);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d688);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model11(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x70e, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x710, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x709, 2);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x705, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x703, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x707, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x713, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x6fc, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x6ff, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x70b, 3);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d7e8);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model20(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x727, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x729, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x721, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x71d, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x71b, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x71f, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x72c, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x714, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x717, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x724, 3);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015d960);
#endif

#ifdef NON_MATCHING
s32 VehicleAudio_GetSample_Model18(void* unused, CAutomobile* vehicle, u16 sampleType) {
    s32 sample;
    switch (sampleType) {
    case 0x76: VEHICLE_MODEL_SFX_LOOKUP(0x740, 2);
    case 0x7a: VEHICLE_MODEL_SFX_LOOKUP(0x742, 3);
    case 0x89: VEHICLE_MODEL_SFX_LOOKUP(0x73a, 3);
    case 0x8d: VEHICLE_MODEL_SFX_LOOKUP(0x736, 2);
    case 0x8f: VEHICLE_MODEL_SFX_LOOKUP(0x734, 2);
    case 0x91: VEHICLE_MODEL_SFX_LOOKUP(0x738, 2);
    case 0x9a: VEHICLE_MODEL_SFX_LOOKUP(0x745, 1);
    case 0x9b: VEHICLE_MODEL_SFX_LOOKUP(0x72d, 3);
    case 0x9c: VEHICLE_MODEL_SFX_LOOKUP(0x730, 4);
    case 0x9e: VEHICLE_MODEL_SFX_LOOKUP(0x73d, 3);
    default: return Automobile2Fn_001c2de0(AudioManager);
    }
    return sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/automobile2", FUN_0015dad8);
#endif

}
