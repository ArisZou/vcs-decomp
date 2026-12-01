#include "common.h"
#include "CVector.h"
#include "CMatrix.h"

extern "C" {
    extern u8 D_004902A8[];
    extern u8 D_004E4910[];
    extern u8* D_0048F048;
    extern s32 D_00486F70;
    extern u8 D_004AD778[];
    extern u8 D_004873F0;
    extern f32 D_004CD168;
    extern u8* D_0048A040;
    extern u8 D_006F50A8[];

    void FUN_001ed840(void* ped, s32 pedType);
    void* FUN_002bd148(s32 size);
    void FUN_00329c68(void* ptr);
    void FUN_001865d8(void* ptr);
    void FUN_002ec618(void* ptr);
    void* FUN_0046fc98(s32 size);
    void FUN_002ec690(void* ptr, void* ped);
    void FUN_001eeca0(void* ped, s32 modelIndex);
    void FUN_003aa608(void* wanted);
    void FUN_0023ad28(void* ped, void* target);
    void FUN_00219340(void* ped, s32 state);
    void FUN_0046fe00(void);
    s32 FUN_00224e48(void* animMgr, void* name);
    void* FUN_0023a860(void* ped);
    void FUN_002d66c8(void* ped);
    void FUN_0032aa78(void* ptr, void* ped);
    void FUN_003cc4d8(void* ptr, void* ped);
    void FUN_003aaeb0(void* wanted);
    void FUN_00477700(void* ptr, s32 flags);
    void FUN_0018fa50(void* ent, s32 unk);
    void FUN_001ee918(void* ped, s32 flags);
    void FUN_001eec70(void* ped);
    void* FUN_001eec40(s32 size);
    void FUN_0018f8f8(void* ent);
    void FUN_001ad600(void* ptr);
    void FUN_00218478(void* ped, void* target);
    void FUN_00218500(void* ped, void* vec);
    void FUN_002185d0(void* ped, s32 unk);
    void FUN_00218640(void* ped, void* vec);
    void FUN_001f13d0(void* ped);
    void FUN_001f0e48(void* ped);
    void FUN_002be8d0(void* ptr);
    void FUN_00178750(void* clump);
    void FUN_001ef918(void* ped, s32 state);
    void FUN_002190c0(void* ped, s32 unk);
    void FUN_00231c20(void* ped);
    void* FUN_00131380(s32 size);
    void* FUN_00130f40(void* mem, s16 modelId, s32 unk);
    void* FUN_002852a8(s32 padIdx);

    extern u8 D_004AD898[];
    extern s32 D_00489F80;
    extern u32 D_004CD124;
    extern f32 D_004CD110;
    extern u32 D_004CD104;
    extern u8* D_00481960;
    extern u8 D_00520D60[];
    extern u8 D_006F44D0[];
    extern u8 D_006F4540[];
    extern u16 D_006F4520;
    extern s32 D_00486F78;

    s32 FUN_00219d50(void* ped);
    void* FUN_002ed8e8(void* ptr);
    void FUN_00238078(void* ped);
    void FUN_00238bb0(void* ped);
    void* FUN_00197908(f32 r, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    void FUN_001ad5e0(f32 alpha, void* ptr);
    void FUN_001f4bf0(void* ped);
    void FUN_00239040(void* ped);
    void FUN_00230348(void* ped);
    void* FUN_00230328(void);
    void FUN_003aa760(void* wanted);
    void FUN_0036d5e8(void* ped);
    u8* FUN_00407120(s32 weaponType);
    s32 FUN_00476098(void* info, u32 flag);
    void* FUN_002159a8(void* ped, void* clump, s32 animId);
    s32 FUN_00286148(void* pad);
    void FUN_002fa458(f32 a, f32 b, void* audio, s32 c, s32 d);
    s32 FUN_00120d50(void* pedTypeInfo, void* ped);
    s32 FUN_00125520(void* a, void* b);
    void FUN_00232b28(f32 speed, void* ped);
    void FUN_0023a320(void* ped, s64 unk);
    void FUN_0020a818(void* ped);
    s32 FUN_003f4818(void* ptr, s32 n);
    f32 FUN_002861d0(void* pad);
    f32 FUN_002852c0(void* pad);
    f32 FUN_00286030(void* pad);
    void* FUN_00215928(void* ped, void* clump, s32 groupId, s32 animId);
    void FUN_0018ece8(void* assoc, void* cb, void* ped);
    void FUN_00237a00(void* ped);
    void FUN_00237ab8(void* ped, void* pad);
    s32 FUN_00286180(void* pad);
    s32 FUN_0037c568(void* cam);
    void FUN_002fa808(void* audio, s32 a, s32 b);
    void FUN_002394d8(void* ped);
    void* FUN_00239888(void* out, void* ped);
    void FUN_00472688(f32 x, f32 y, f32 z, void* ent);
    s32 FUN_002a2e30(void* ptr);
    void FUN_00232de8(void* ped, void* pad);
    void FUN_002343e0(void* ped, void* pad);
    s32 FUN_0023ad18(void* ped);
    void FUN_00233728(void* ped, void* pad);
    void FUN_002339d0(void* ped, void* pad);
    void FUN_00233c80(void* ped, void* pad);
    s32 FUN_001fd9e0(void* ped);
    void* FUN_00218990(void* ped);
    s32 FUN_00204c40(void* ped);
    void FUN_00392f10(void* ped);
    void FUN_00233ff0(void* ped, void* pad);
    void FUN_00235d30(void* ped, void* pad);
    void FUN_002189e0(void* out, void* ped);
    s32 FUN_002864a8(void* pad);
    s32 FUN_004776f0(void);
    void FUN_003bc8f8(void* ped);
    void FUN_00233920(void* ped, void* pad);
    void* FUN_00215868(f32 blend, void* ped, void* clump, s32 groupId, s32 animId);
    s32 FUN_00219438(void* ped);
    void FUN_00301500(void* ped);
    s32 FUN_001fda78(void* ped);
    void FUN_00237048(void* ped, void* pad);
    void FUN_002ce018(void* weap, s32 a, void* ped);
    void FUN_00237818(void* ped);
    f32 FUN_0044a648(f32 y, f32 x);
    f32 FUN_00369178(f32 angle);
    void FUN_001f0cb0(f32 angle, void* ped, s32 a, s32 b, s32 c);
    s32 FUN_0030c984(f32 val);
    void FUN_00203a70(void* ped, s32 time);
    void* FUN_0024a430(void);
    void FUN_003c3250(void* ent);
    void* FUN_00224f98(void* animMgr, s32 groupId, s32 animId);
    void FUN_0030a628(void);

    extern u8 D_004E4A78[];
    extern u8 D_004CD128;
    extern u8 D_00481CD8;

    s32 FUN_0023ae08(void* ped);
    void FUN_0018eb70(f32 time, void* assoc);
    u32 FUN_00408058(void);
    s64 FUN_00443bc8(u32 a, s32 b);
    void FUN_00210720(void* ped);
    void FUN_0018ed00(void* assoc);
    void FUN_0018e610(void* assoc, s32 flags);
    extern f32 D_006F4CB8;
    extern s32 D_006F4D14;
    extern u8 D_004AD940[];
    extern s32 D_00486F84;
    extern s32 D_00486F88;

    f32 FUN_00232b90(void* ped);
    s32 FUN_00285690(void* pad);
    s32 FUN_002857e8(void* pad);
    s32 FUN_0023a538(void* ped);
    void FUN_00347d20(f32 x, f32 y, f32 z, void* phys);
    s32 FUN_00123578(void* pedTypeMgr, void* ped);
    void FUN_00233278(void* ped, void* pad);
    void FUN_003562c0(void* phys, void* vec);
    void FUN_002333c0(void* ped, void* pad);
    s32 FUN_00286050(void* pad);
    void FUN_001d1930(void* ped);
    void FUN_002159e8(void* ped, void* out);
    void FUN_00212290(void* ped);
    void FUN_00209cd0(void* ped, s32 animId, s32 unk);
    s32 FUN_002838e8(void* pad);
    void FUN_003cbb98(s32 id, s32 unk);
    void* FUN_001566e0(void* clump);
    void FUN_003cbc88(s32 id);
    f32 FUN_003690b0(f32 x1, f32 y1, f32 x2, f32 y2);
    s32 FUN_00286580(void* pad);
    s32 FUN_00286578(void* pad);
    void FUN_0030a468(void* ped, s32 unk);
    void FUN_0030a150(void* ped, s32 time, s32 unk);
    void FUN_00376b98(void* cam);
    s32 FUN_002d0320(void* weap);
    void FUN_002c0f98(void* weap, void* ped, void* pos);
    s32 FUN_00125f78(void* intel);
    void FUN_0018ecd0(void* assoc, void* cb, void* ped);
    void FUN_00232a40(void* ped);
    extern f32 D_006F4500;
    extern f32 D_006F4504;
    extern f32 D_006F4508;
    extern f32 D_006F450C;
    extern f32 D_006F44D4;
    extern f32 D_006F44D8;
    extern f32 D_006F44DC;
    extern f32 D_006F44E0;
    extern f32 D_006F44E4;
    extern f32 D_006F44E8;
    extern f32 D_006F44EC;
    extern f32 D_006F44F0;
    extern f32 D_006F44F4;
    extern f32 D_006F44F8;
    extern f32 D_006F44FC;
    extern f32 D_00486F8C;
    extern s32 D_0048A630;

    s32 FUN_00286928(void* pad);
    s32 FUN_00286a20(void* pad);
    void FUN_002962d8(void* out, void* cam, void* ped);
    f32 FUN_0044a448(f32 x);
    f32 FUN_003690e0(f32 angle);
    s32 FUN_001908c0(void* p1, void* p2, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4);
    void FUN_002c04c8(void* colPoint);
    void FUN_00201ef0(void* ped);
    s32 FUN_002ceb08(void* weap);
    s32 FUN_001d25c0(void* ped, void* target);
    s32 FUN_001243d0(void* pedTypeMgr, void* weap);
    void FUN_00121df0(void* ptr, void* ped, void* target, s32 unk);
    void FUN_0032a288(void* ptr, void* ped, void* pad, void* out);
    s32 FUN_00124c20(void* ptr, void* ped, void* out);
    void FUN_0032bc90(void* ptr, void* out, void* ped, s32 unk);
    void FUN_00123b78(void* ptr, void* ped, void* out);
    void FUN_003cd5c0(void* ptr, void* ped, void* out);
    void FUN_003cd208(void* ptr, void* out, void* ped);
    u32 FUN_00329cb0(void* ptr);
    void FUN_00201dc0(void* ped);
    void FUN_0037c488(void* cam, s32 mode, s32 a, s32 b);
    extern u8 D_00486F7C;
    extern s32 D_00488EB4;
    extern s16 D_006F4CA8;
    extern s16 D_006F4CC0;
    extern f32 D_00486F80;
    extern f32 D_004CD300;
    extern u8 D_00474108[];

    s32 FUN_00286500(void* pad);
    void FUN_00318f20(void);
    void FUN_001d0820(void* ped);
    s32 FUN_00286100(void* pad);
    void FUN_002357f8(void* ped, void* pad);
    s32 FUN_00235c70(void* ped);
    void FUN_001d0198(void* ped, s32 a, s32 b);
    void FUN_00392e68(void* ped);
    f32 FUN_0044aa28(f32 a, f32 b);
    void FUN_001d0970(void* ped, void* target);
    s32 FUN_00286e30(void* pad);
    s32 FUN_002d7240(void* ped);
    s32 FUN_002d68c8(void* ped);
    void FUN_00236f80(void* ped);
    void FUN_00318de8(f32 a, void* pos, s32 r, s32 g, s32 b, s32 alpha, void* ent);
    s32 FUN_0023a768(void* ped, void* pos, void* weap);
    void FUN_0023a420(void* ped);
    s32 FUN_00286808(void* pad);
    s32 FUN_00286850(void* pad);
    void FUN_002d6dc0(void* ped, s32 dir);
    void FUN_00381478(void* cam, void* pos);
    s32 FUN_001fa830(void* ped);
    void FUN_002edcd8(void* path, void* outPos, s32 unk);
    void* FUN_0038e9f8(void* modelInfo, void* pos, void* outIdx);
    extern u32* D_00487A98;
    extern s32 D_004CD324;
    extern s32 D_00481CF8;

    s32 FUN_002a9e08(void);
    s32 FUN_00286458(void* pad);
    s32 FUN_00286408(void* pad);
    void FUN_001dd560(f32 a, void* ped);
    void FUN_002376a8(void* ped, s32 slot);
    void FUN_002376e0(void* ped, s32 weaponType);
    void FUN_00200238(void* ped, s32 weaponType);
    s32 FUN_00285700(void* pad);
    s32 FUN_00285858(void* pad);
    s32 FUN_002cea98(void* weap);
    void FUN_00231a80(void* ped);
    void FUN_003aab80(void* wanted);
    void FUN_003aac80(void* wanted);
    s32 FUN_001ef4c0(void* ped, void* nearPed, s32 unk);
    void FUN_0018ec48(void* dst, void* src);
    void FUN_00212d20(void);
    void FUN_001eeeb8(void* ped);
    s32 FUN_003c4318(void* ped, void* target);
    void FUN_00205c20(void* ped, void* attacker, s32 time);
    void FUN_00218750(void* ped);
    void FUN_003021c0(void* ped);
    void FUN_003bc778(void* ped);
    void FUN_00194858(f32 r, void* pos, s32 a, s16* outCount, s32 max, s32* outArr, s32 b, s32 c, s32 d);
    void FUN_00433378(void* veh);
    extern u8 D_00487490[];
    extern s32 D_00489F8C;

    void FUN_002bf1a8(void* vec);
    void FUN_00406ef8(void* pos, s32 unk);
    s32 FUN_00406e18(f32 z, void* pos, s64 a, s32 b);
    s32 FUN_00268e98(f32 r, void* pathFind, void* pos, s32 a, s32 max, void* outArr, s32 b, s32 c, s32 d);
    f32 FUN_004080b8(void);
    void FUN_00238eb8(f32 dist, void* ped, f32* outPos, u8 idx);
    s32 FUN_0018fc88(void* p1, void* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    s32 FUN_00255da8(void);
    s32 FUN_002b4590(u16 modelId);
    s32 FUN_002b4598(u16 modelId);
    s32 FUN_003ea040(void* veh);
    void FUN_003bb670(void* ped, s32 eventId, void* src);
    void FUN_00174a90(void* ped, s32 soundId);
    extern u8* D_00487AA4;
    extern u8 D_00486F90[];

    u8 FUN_00239420(void* ped);
    u8 FUN_00239430(void* ped);
    u8 FUN_00239440(void* ped);
    void FUN_00219418(void* ped, s32 unk);
    void FUN_00178770(void* clump, s32 unk);
    void* FUN_003f3968(void* veh, s32 seat);
    void FUN_002161f8(void);
    void FUN_001d8e20(void* ped, void* outPos, s32 boneId);
    void FUN_00201300(void* ped);
    void FUN_003aac38(void* wanted);
    s32 FUN_00471818(void* pool, s32 handle);
    s32 FUN_0023a870(f32 amount, void* ped, s64 drain);
    s32 FUN_002861f0(void* pad);
    void* FUN_0023ac08(void* ped);
    void FUN_00217188(void* ped, void* pos);
    void FUN_00216b60(void* ped, void* pos);
    void FUN_00217950(void* ped);
    void FUN_0037bf30(void* cam);
    void FUN_001fa3d8(void* ped, void* target);
    void FUN_0036d4f8(void* ent, void* refPtr);
    void FUN_0036d480(void* ent, void* refPtr);
    void FUN_00210770(void);

    void FUN_0022fb98(void* ped);
    void FUN_0022ff20(void* ped);
}

#ifdef NON_MATCHING
extern "C" void* FUN_0022f708(void* ped, s32 modelIndex) {
    u8* p = (u8*)ped;
    FUN_001ed840(ped, 0);
    *(void**)(p + 0x5C) = D_004902A8;
    for (s32 i = 0xE; i >= 0; i--) {}
    *(s32*)(p + 0xC64) = 0;
    *(s32*)(p + 0xCB0) = 0;
    *(u64*)(p + 0xCC8) = (*(u64*)(p + 0xCC8) & 0xFF49FFFFFFFFFFFFULL) | 0x400000000000ULL;
    *(s32*)(p + 0xCB4) = 0;
    *(s32*)(p + 0xD00) = 0;
    *(s32*)(p + 0xD08) = 0;
    *(s32*)(p + 0xD04) = 0;
    *(s32*)(p + 0xD14) = 0;
    *(s32*)(p + 0xD1C) = 0;
    *(s32*)(p + 0xD18) = 1;

    u32* extra = (u32*)FUN_002bd148(0x18B0);
    extra[0] = 0;
    FUN_00329c68(extra + 1);
    FUN_001865d8(extra + 0x27);
    FUN_002ec618(extra + 0x2C);
    extra[0x5DD] = 0;
    u32* list = (u32*)FUN_0046fc98(0x24);
    list[0] = (u32)list;
    list[1] = (u32)list;
    extra[0x5DD] = (u32)list;
    for (s32 i = 4; i >= 0; i--) {}
    *(u32**)(p + 0xCEC) = extra;
    FUN_002ec690(extra + 0x2C, ped);
    FUN_001eeca0(ped, modelIndex);
    *(s32*)(p + 0xCF8) = 0;
    *(u64*)(p + 0xCC8) &= 0xFFF7FFFFFFFFFFFFULL;
    FUN_0022ff20(ped);
    FUN_003aa608(p + 0x900);
    p[0xCC8] = 0;
    *(s32*)(p + 0xC60) = 0;
    p[0x789] = 0;
    *(s32*)(p + 0xCD8) = 0;
    *(u64*)(p + 0xCC8) &= 0xFFFFFBFFFFFFFFFFULL;
    FUN_0023ad28(ped, NULL);
    FUN_00219340(ped, 1);
    p[0xCC9] = 0;
    *(s32*)(p + 0xCD4) = 0;
    *(f32*)(p + 0xCD0) = 150.0f;
    *(u64*)(p + 0xCC8) = (*(u64*)(p + 0xCC8) & 0xFFFEDDFFFFFFFFFFULL) | 0x100000000000ULL;
    *(u64*)(p + 0x1D8) &= ~8ULL;
    *(f32*)(p + 0xC68) = 150.0f;
    *(s32*)(p + 0xC74) = 0;
    *(s32*)(p + 0xC6C) = 0;
    *(s32*)(p + 0xC70) = 0;
    *(s32*)(p + 0xCA8) = 0;
    *(s32*)(p + 0xCAC) = 0;
    *(s32*)(p + 0xCB8) = 0;
    *(s32*)(p + 0xCBC) = 0;
    *(s32*)(p + 0xCC0) = 0;
    *(s32*)(p + 0xCC4) = 0;
    s32* arr = (s32*)(p + 0xC84);
    for (s32 i = 3; i >= 0; i--) {
        *arr = -1;
        arr--;
    }
    for (s32 i = 0; i < 6; i++) {
        u8* entry = *(u8**)(p + 0xCEC) + i * 0x20;
        CVectorPad zeroVec;
        zeroVec.x = 0.0f;
        zeroVec.y = 0.0f;
        zeroVec.z = 0.0f;
        *(CVectorPad*)(entry + 0x17D0) = zeroVec;
        *(s32*)(entry + 0x17E0) = 0;
        *(u64*)(entry + 0x17E0) &= 0xFFFFFFFEFFFFFFFFULL;
    }
    for (s32 i = 0; i < 6; i++) {
        *(s32*)(*(u8**)(p + 0xCEC) + i * 4 + 0x1890) = 0;
    }
    *(s16*)(p + 0xD10) = 0;
    *(s32*)(p + 0xCE0) = 0;
    if (D_0048F048 == NULL) {
        FUN_0046fe00();
    }
    D_00486F70 = FUN_00224e48(D_0048F048, D_004AD778);
    CVectorPad zeroVec;
    zeroVec.x = 0.0f;
    zeroVec.y = 0.0f;
    zeroVec.z = 0.0f;
    *(CVectorPad*)(p + 0xC90) = zeroVec;
    *(s32*)(p + 0xCF0) = 0;
    p[0xD12] = 0;
    *(s32*)(p + 0xCF4) = 0;
    p[0xCCC] = 0;
    void* task = FUN_0023a860(ped);
    typedef void (*Fn)(void*, void*);
    ((Fn)(*(void**)(*(u8**)task + 0x1C)))(task, ped);
    FUN_0022fb98(ped);
    FUN_002d66c8(ped);
    return ped;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0022f708);
#endif

extern "C" void FUN_0022fb98(void* ped) {
    u8* p = (u8*)ped;
    FUN_0032aa78(*(u8**)(p + 0xCEC) + 4, ped);
    FUN_003cc4d8(p + 0x7E0, ped);
}

#ifdef NON_MATCHING
extern "C" void FUN_0022fbd8(void* ped, u32 flags) {
    u8* p = (u8*)ped;
    *(void**)(p + 0x5C) = D_004902A8;
    FUN_003aaeb0(p + 0x900);
    if (*(void**)(p + 0xCEC) != NULL) {
        FUN_00477700(*(void**)(p + 0xCEC), 3);
    }
    *(void**)(p + 0xCEC) = NULL;
    u8* ent = *(u8**)(p + 0xCF8);
    if (ent != NULL) {
        FUN_0018fa50(ent, 1);
        D_004873F0 = 1;
        ent = *(u8**)(p + 0xCF8);
        if (ent != NULL) {
            typedef void (*DtorFn)(void*, s32);
            ((DtorFn)(*(void**)(*(u8**)(ent + 0x5C) + 0x10)))(ent, 3);
        }
        D_004873F0 = 0;
        *(void**)(p + 0xCF8) = NULL;
    }
    FUN_001ee918(ped, 0);
    if (flags & 1) {
        FUN_001eec70(ped);
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0022fbd8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0022fc98(s32 playerIndex, s32 modelIndex) {
    void** pPed = (void**)(D_004E4910 + playerIndex * 0x190);
    void* mem = FUN_001eec40(0xD20);
    u8* ped = (u8*)FUN_0022f708(mem, modelIndex);
    *pPed = ped;
    CMatrix* mat = (CMatrix*)ped;
    CVectorPad pos = mat->pos;
    mat->SetRotateZOnly(0.0f);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    mat->pos = pos;
    FUN_0018f8f8(*pPed);
    ((u8*)(*pPed))[0x78E] = 100;
    FUN_0022fb98(*pPed);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0022fc98);
#endif

extern "C" void FUN_0022fe38(s32 playerIndex) {
    u8* ped = *(u8**)(D_004E4910 + playerIndex * 0x190);
    *(u64*)(ped + 0xCC8) |= 0x80000000000000ULL;
    FUN_0018fa50(*(void**)(D_004E4910 + playerIndex * 0x190), 0);
}

extern "C" void FUN_0022fe88(s32 playerIndex) {
    FUN_0018f8f8(*(void**)(D_004E4910 + playerIndex * 0x190));
    u8* ped = *(u8**)(D_004E4910 + playerIndex * 0x190);
    *(u64*)(ped + 0xCC8) &= ~0x80000000000000ULL;
}

extern "C" void FUN_0022fef0(u8* ped) {
    if (*(void**)(ped + 0xCEC) != NULL) {
        FUN_0032aa78(*(u8**)(ped + 0xCEC) + 4, ped);
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_0022ff20(void* ped) {
    u8* p = (u8*)ped;
    FUN_0022fb98(ped);
    p[0xCCA] = 0;
    *(u64*)(p + 0xCC8) &= 0xFFFFFEFFFFFFFFFFULL;
    FUN_001ad600(D_006F50A8);
    p[0xCCB] = 0;
    *(s32*)(p + 0xC88) = 0;
    *(u64*)(p + 0xCC8) &= 0xFFFFF7FFFFFFFFFFULL;
    D_004CD168 = 1.0f;
    FUN_00218478(ped, NULL);
    CVector zero1 = {0.0f, 0.0f, 0.0f};
    FUN_00218500(ped, &zero1);
    FUN_002185d0(ped, 0);
    CVector zero2 = {0.0f, 0.0f, 0.0f};
    FUN_00218640(ped, &zero2);
    *(s32*)(p + 0x558) = 0;
    *(s32*)(p + 0x8A4) = 0;
    *(s32*)(p + 0x280) = 0;
    *(u64*)(p + 0x130) |= 1ULL;
    *(u64*)(p + 0x48) |= 0x200ULL;
    FUN_001f13d0(ped);
    FUN_001f0e48(ped);
    *(u64*)(p + 0x1D0) &= ~0x1000ULL;
    *(u64*)(p + 0x1C8) = (*(u64*)(p + 0x1C8) & ~8ULL) | 0x80000ULL;
    if (*(void**)(p + 0x6B0) != NULL) {
        FUN_002be8d0(*(void**)(p + 0x6B0));
    }
    FUN_00178750(*(void**)(p + 0x50));
    FUN_00219340(ped, 1);
    FUN_001ef918(ped, 1);
    FUN_002190c0(ped, 0);
    *(s32*)(p + 0xC64) = 0;
    p[0xCC8] = 0;
    p[0xCC9] = 0;
    *(s32*)(p + 0xC74) = 0;
    *(s32*)(p + 0x308) = 0x1E;
    *(u64*)(p + 0x1C8) &= ~0x20000000ULL;
    FUN_00231c20(ped);
    *(u64*)(p + 0xCC8) |= 0x100000000000ULL;
    (*(u8**)(p + 0x554))[0x17] = 0x32;
    *(s32*)(p + 0xCA8) = 0;
    if (*(s32*)(p + 0x858) != 0) {
        *(u64*)(p + 0x48) |= 0x200ULL;
    }
    *(s32*)(p + 0x858) = 0;
    *(u64*)(p + 0xCC8) &= 0xFFF7FFFFFFFFFFFFULL;
    *(s32*)(p + 0x764) = 0;
    if (*(void**)(p + 0xCF8) == NULL) {
        void* mem = FUN_00131380(0x1F0);
        u8* ent = (u8*)FUN_00130f40(mem, *(s16*)(D_0048A040 + 0x86), 0);
        *(u8**)(p + 0xCF8) = ent;
        ent[0x1DC] = 5;
        FUN_0018f8f8(*(void**)(p + 0xCF8));
    }
    CVectorPad zeroPad;
    zeroPad.x = 0.0f;
    zeroPad.y = 0.0f;
    zeroPad.z = 0.0f;
    *(CVectorPad*)(p + 0xD00) = zeroPad;
    CMatrix* dst = *(CMatrix**)(p + 0xCF8);
    *dst = *(CMatrix*)p;
    *(u64*)(*(u8**)(p + 0xCF8) + 0x48) &= ~0x80000ULL;
    *(u64*)(*(u8**)(p + 0xCF8) + 0x48) &= ~0x200ULL;
    *(u64*)(*(u8**)(p + 0xCF8) + 0x48) &= ~0x400000000000ULL;
    *(u64*)(p + 0x48) &= 0xFFF7FFFFFFFFFFFFULL;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0022ff20);
#endif

extern "C" void* FUN_00230328(void) {
    return FUN_002852a8(0);
}

#ifdef NON_MATCHING
extern "C" void FUN_00230348(void* ped) {
    u8* p = (u8*)ped;
    if (*(s32*)(p + 0x820) != 0) return;
    if (D_00489F80 == 0) return;
    if (*(s32*)(p + 0x8C4) == 0x37) return;
    if (FUN_00219d50(ped) != 0) return;
    s32 curWep = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
    if ((u32)curWep < 32 && ((1U << curWep) & 0x73000U)) return;

    f32 bestDot = 0.0f;
    u8* bestPed = NULL;
    u16 count = *(u16*)(p + 0x77A);
    for (s32 i = 0; i < (s32)count; i++) {
        u8* nearPed = *(u8**)(p + 0x6F8 + i * 4);
        f32 dx = *(f32*)(nearPed + 0x30) - *(f32*)(p + 0x30);
        f32 dy = *(f32*)(nearPed + 0x34) - *(f32*)(p + 0x34);
        f32 dz = *(f32*)(nearPed + 0x38) - *(f32*)(p + 0x38);
        f32 d2 = dx * dx + dy * dy + dz * dz;
        if (d2 < 2.25f) {
            if (*(s32*)(nearPed + 0x8C4) != 0x3A) {
                return;
            }
            f32 inv = 1.0f / sqrtf(d2);
            f32 dot = dx * inv * *(f32*)(p + 0x10) + dy * inv * *(f32*)(p + 0x14) + dz * inv * *(f32*)(p + 0x18);
            if (bestDot < dot) {
                bestDot = dot;
                bestPed = nearPed;
            }
        }
    }

    typedef u8* (*GetIntelFn)(void*);
    typedef void (*SetPartnerFn)(void*, void*, void*, s32);
    u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
    if (*(u8**)(intel + 0xC) == NULL) {
        if (bestPed != NULL) {
            u8* i1 = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
            ((SetPartnerFn)(*(void**)(*(u8**)(i1 + 0x28) + 0x18)))(i1, ped, bestPed, 0);
            u8* i2 = ((GetIntelFn)(*(void**)(*(u8**)(bestPed + 0x5C) + 0x70)))(bestPed);
            ((SetPartnerFn)(*(void**)(*(u8**)(i2 + 0x28) + 0x18)))(i2, bestPed, ped, 0);
        }
    } else {
        if ((*(u64*)(*(u8**)(intel + 0xC) + 0x48) & 0xE) == 6) {
            u8* partner = *(u8**)(intel + 0xC);
            if (*(s32*)(partner + 0x8C4) == 0x3A) {
                u8* pi = ((GetIntelFn)(*(void**)(*(u8**)(partner + 0x5C) + 0x70)))(partner);
                if (*(void**)(pi + 0xC) == ped) {
                    u8* i1 = ((GetIntelFn)(*(void**)(*(u8**)(partner + 0x5C) + 0x70)))(partner);
                    ((SetPartnerFn)(*(void**)(*(u8**)(i1 + 0x28) + 0x18)))(i1, partner, NULL, 0);
                    u8* i2 = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
                    ((SetPartnerFn)(*(void**)(*(u8**)(i2 + 0x28) + 0x18)))(i2, ped, NULL, 0);
                }
            }
        }
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00230348);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00230640(void* ped) {
    u8* p = (u8*)ped;
    FUN_002ed8e8(*(u8**)(p + 0xCEC) + 0xB0);
    if (*(u64*)(p + 0x48) & 0x8000000000000ULL) {
        return;
    }
    if (p[0xCC9] == 0 || --p[0xCC9] == 0) {
        *(s32*)(p + 0xC74) = 0;
    }
    if (*(s32*)(p + 0x920) > 0) {
        FUN_00238078(ped);
    }
    FUN_00238bb0(ped);

    u8* ground = *(u8**)(p + 0x514);
    if (ground != NULL && (*(u64*)(ground + 0x48) & 0xE) == 4 && *(s32*)(ground + 0x354) == 1) {
        *(u64*)(p + 0x1D0) |= 0x10ULL;
    } else if ((((*(u64*)(p + 0x48) >> 0x36) + D_004CD124) & 0xF) == 0) {
        CVectorPad pos = *(CVectorPad*)(p + 0x30);
        u8* hit = (u8*)FUN_00197908(7.0f, &pos, 0, 0, 1, 0, 0, 0, 0);
        if (hit != NULL && *(s32*)(hit + 0x354) == 1) {
            *(u64*)(p + 0x1D0) |= 0x10ULL;
        } else {
            *(u64*)(p + 0x1D0) &= ~0x10ULL;
        }
    }

    if (*(u64*)(p + 0xCC8) & 0x10000000000ULL) {
        if ((s32)(p[0xCCA] - 1) < 1) {
            p[0xCCA] = 0;
            FUN_001ad600(D_006F50A8);
            *(u64*)(p + 0xCC8) &= ~0x10000000000ULL;
        } else {
            p[0xCCA]--;
        }
    }
    if (p[0xCCA] != 0) {
        FUN_001ad5e0((f32)p[0xCCA] * 0.003921569f, D_006F50A8);
    }

    FUN_001f4bf0(ped);
    FUN_00239040(ped);
    FUN_00230348(ped);
    if ((*(u64*)(p + 0x48) >> 0x11) & 1) {
        return;
    }

    void* pad = FUN_00230328();
    FUN_003aa760(p + 0x900);
    FUN_0036d5e8(ped);

    if (*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) == 0x23) {
        u8* wInfo = FUN_00407120(0x23);
        s32 animId = FUN_00476098(wInfo, 0x200000) ? 0x37 : 0xD6;
        u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), animId);
        f32 spin = *(f32*)(p + 0xCBC);
        if (assoc != NULL && (*(f32*)(assoc + 0x28) - *(f32*)(assoc + 0xC) < *(f32*)(wInfo + 0x48))) {
            if (*(s32*)(p + 0x8C4) == 0x10) {
                if (spin < 0.45f) {
                    spin += D_004CD110 * 0.013f;
                    *(f32*)(p + 0xCBC) = spin;
                    if (spin > 0.45f) {
                        *(f32*)(p + 0xCBC) = 0.45f;
                    }
                }
                if (FUN_00286148(pad) != 0 && *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x584) > 0 &&
                    *(f32*)(wInfo + 0x44) <= *(f32*)(assoc + 0x28)) {
                    FUN_002fa458(0.0f, 1.0f, D_00520D60, *(s32*)(p + 0x60), 0xBF);
                } else {
                    FUN_002fa458(*(f32*)(p + 0xCBC) * 2.2222223f, 1.0f, D_00520D60, *(s32*)(p + 0x60), 0xC0);
                }
                goto after_minigun;
            }
        }
        if (spin > 0.0f) {
            if (spin >= 0.45f) {
                FUN_002fa458(0.0f, 1.0f, D_00520D60, *(s32*)(p + 0x60), 0xC1);
            }
            f32 newSpin = *(f32*)(p + 0xCBC) - D_004CD110 * 0.003f;
            *(f32*)(p + 0xCBC) = newSpin;
            if (newSpin < 0.0f) {
                *(f32*)(p + 0xCBC) = 0.0f;
            }
        }
    }
after_minigun:

    if (*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) == 0xB &&
        *(s32*)(p + 0x8C4) != 0x10 &&
        FUN_00219d50(ped) == 0) {
        typedef u8* (*GetIntelFn)(void*);
        typedef s32 (*GetTypeFn)(void*);
        u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
        s32 pType = ((GetTypeFn)(*(void**)(*(u8**)(intel + 0x28) + 8)))(intel);
        u8* typeInfo = (u8*)FUN_00120d50(*(u8**)(D_00481960 + 8) + pType * 0x40, ped);
        if ((f32)typeInfo[0x14] > 0.0f) {
            u8* i1 = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
            if (*(void**)(i1 + 0xC) != NULL) {
                u8* i2 = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
                u8* i3 = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
                if (FUN_00125520(i2, *(void**)(i3 + 0xC)) != 0) {
                    FUN_002fa458(0.0f, 1.0f, D_00520D60, *(s32*)(p + 0x60), 0x36);
                    goto after_chainsaw_sound;
                }
            }
            FUN_002fa458(0.0f, 1.0f, D_00520D60, *(s32*)(p + 0x60), 0x35);
        } else {
            FUN_002fa458(0.0f, 1.0f, D_00520D60, *(s32*)(p + 0x60), 0x34);
        }
    }
after_chainsaw_sound:

    if (FUN_00219d50(ped) == 0 || *(void**)(p + 0x480) == NULL || *(s32*)(*(u8**)(p + 0x480) + 0x354) != 8) {
        s32 moveState = *(s32*)(p + 0x8D4);
        if (moveState == 4) {
            FUN_00232b28(0.3f, ped);
        } else if (moveState != 5) {
            FUN_00232b28(1.0f, ped);
        }
    }

    s32 state = *(s32*)(p + 0x8C4);
    if (state == 0x3A) {
        FUN_0023a320(ped, 0);
        return;
    }
    if (state == 0x39) {
        FUN_0023a320(ped, 0);
        if (*(u32*)(p + 0x6E8) + 4000U < D_004CD104) {
            FUN_0020a818(ped);
        }
        return;
    }
    if (state == 0x37 && *(s32*)(p + 0x8A4) != 0x10) {
        u8* veh = *(u8**)(p + 0x480);
        if ((*(s32*)(veh + 0x354) != 0 && *(s32*)(veh + 0x354) != 4) || veh == NULL) {
            return;
        }
        if (FUN_003f4818(veh + 0x3B0, 2) != 2) {
            return;
        }
        u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 0x4B);
        if (!(*(u8*)(*(u8**)(p + 0x480) + 0x234) & 1)) {
            if (assoc != NULL) {
                goto open_door;
            }
            assoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 0x4C);
            if (assoc != NULL) {
                goto open_door;
            }
            if (pad == NULL || (FUN_002861d0(pad) == 0.0f && FUN_002852c0(pad) == 0.0f && FUN_00286030(pad) == 0.0f)) {
                u8* v = *(u8**)(p + 0x480);
                v[0x234] |= 1;
                s32 animId = (*(u64*)(v + 0x260) & 0x8000000000000ULL) ? 0x4C : 0x4B;
                void* a = FUN_00215928(ped, *(void**)(p + 0x50), 0, animId);
                FUN_0018ece8(a, (void*)FUN_0030a628, ped);
                return;
            }
        }
        if (assoc == NULL) return;
    open_door:
        u8* v = *(u8**)(p + 0x480);
        if (v != NULL && !((*(u8**)(v + 0x160))[0xD1] & 1)) {
            typedef void (*VehDoorFn)(f32, void*, s32, s32);
            ((VehDoorFn)(*(void**)(*(u8**)(v + 0x5C) + 0x8C)))(*(f32*)(assoc + 0x28), v, 10, 0x4B);
        }
        return;
    }

    if (*(s32*)(p + 0x8A4) == 0) {
        FUN_001ef918(ped, 1);
    }
    FUN_00237a00(ped);
    if (*(u64*)(p + 0x1C8) & 0x2000ULL) {
        FUN_00237ab8(ped, pad);
    }

    if (pad != NULL && FUN_00286180(pad) != 0) {
        s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
        if (FUN_0037c568(D_006F44D0) == 0 && !((*(u64*)(p + 0xE8) >> 0x28) & 1)) {
            if ((u32)(wt - 0x1E) < 2) {
                FUN_002fa808(D_00520D60, 0x3B, 0);
            } else if (wt == 0x20) {
                FUN_002fa808(D_00520D60, 0x3C, 0);
            }
        }
    }

    switch (*(s32*)(p + 0x8C4)) {
    case 0:
    case 1:
    case 8:
    case 9:
    case 0x10:
    case 0x11:
    case 0x16:
    case 0x24:
    case 0x32:
    case 0x33:
        if (!(*(u64*)(p + 0xCC8) & 0x8000000000000ULL) && *(s32*)(p + 0x8C4) == 0x33) {
            s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
            if ((wt == 0x18 || wt == 0x19 || wt == 0x1A || wt == 0x1B) && (*(u64*)(p + 0x1D8) & 8)) {
                FUN_00219340(ped, 0x32);
                FUN_002394d8(ped);
                *(u64*)(p + 0xCC8) &= ~0x10000000000000ULL;
            }
        }
        if ((*(u64*)(p + 0xCC8) & 0x18000000000000ULL) == 0x18000000000000ULL) {
            CVector pos;
            FUN_00239888(&pos, ped);
            FUN_00472688(pos.x, pos.y, pos.z, *(void**)(p + 0xCF8));
            *(u64*)(p + 0xCC8) &= ~0x10000000000000ULL;
        }
        if (*(s32*)(p + 0x858) == 0 || (*(u64*)(p + 0xCC8) & 0x20000000000000ULL)) {
            if (FUN_0037c568(D_006F44D0) != 0) {
                if (pad != NULL) FUN_00233c80(ped, pad);
            } else if (FUN_002a2e30(D_006F4540) != 0) {
                if (pad != NULL) FUN_002339d0(ped, pad);
            } else if (*(s32*)(p + 0x8C4) == 0x11) {
                if (pad != NULL) {
                    typedef u8* (*GetIntelFn)(void*);
                    u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
                    if (FUN_0023ad18(ped) == 0 && !((*(u32*)(intel + 8) >> 10) & 1)) {
                        FUN_00232de8(ped, pad);
                    } else {
                        FUN_00233728(ped, pad);
                    }
                }
            } else {
                s32 st = *(s32*)(p + 0x8C4);
                if ((*(u64*)(p + 0xCC8) & 0x8000000000000ULL) &&
                    (st == 0x16 || st == 0x10 || st == 0x33 || st == 0x32 ||
                     (st == 1 && (*(u64*)(p + 0xCC8) & 0x20000000000000ULL) && *(s32*)(p + 0x858) != 0 &&
                      (*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x57C) == 2 || *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x57C) == 0)))) {
                    if (pad != NULL) FUN_002343e0(ped, pad);
                } else {
                    if (pad != NULL && st != 0x33) FUN_00232de8(ped, pad);
                }
            }
        }
        if (*(s32*)(p + 0x8C4) != 0x32) {
            if (FUN_001fd9e0(ped) == 0) break;
            if (*(s32*)(p + 0x8C4) == 0x24) goto after_switch;
        }
        if (pad != NULL) {
            FUN_00235d30(ped, pad);
            goto after_switch;
        }
        goto after_fire;

    case 6:
    case 0xB:
        goto handle_jump_fall;
    case 7:
        {
            u8* ent = (u8*)FUN_00218990(ped);
            FUN_00218500(ped, ent + 0x30);
        }
    handle_jump_fall:
        {
            s32 ms = *(s32*)(p + 0x8D4);
            if (ms == 4) *(f32*)(p + 0xC64) = 1.8f;
            else if (ms == 2 || ms == 6) *(f32*)(p + 0xC64) = 1.0f;
            else if (ms == 5) *(f32*)(p + 0xC64) = 2.5f;
            else *(f32*)(p + 0xC64) = 0.0f;
            FUN_00231c20(ped);
            if (FUN_00204c40(ped) != 0) {
                FUN_00392f10(ped);
                FUN_001ef918(ped, 1);
            }
        }
        goto after_switch;

    case 0xC:
        if ((u32)(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) - 0x1E) < 2) {
            if (pad != NULL) FUN_00233c80(ped, pad);
        } else {
            if (pad != NULL) FUN_00233ff0(ped, pad);
        }
        if (FUN_001fd9e0(ped) != 0) {
            if (pad != NULL) {
                FUN_00235d30(ped, pad);
                goto after_switch;
            }
            goto after_fire;
        }
        break;

    case 0x18:
    case 0x19:
        {
            CVectorPad t1, t2;
            FUN_002189e0(&t1, ped);
            f32 dx = t1.x - *(f32*)(p + 0x30);
            FUN_002189e0(&t2, ped);
            f32 dy = t2.y - *(f32*)(p + 0x34);
            if (!(*(u64*)(p + 0x1C8) & 0x20000010000ULL)) {
                f32 dist = sqrtf(dx * dx + dy * dy);
                *(f32*)(p + 0xC64) = dist + dist;
                if (*(f32*)(p + 0xC64) > 2.0f) *(f32*)(p + 0xC64) = 2.0f;
            } else {
                *(f32*)(p + 0xC64) = 0.0f;
            }
            if (pad != NULL && *(s16*)((u8*)pad + 0x96) == 0) {
                bool pressed = false;
                if (FUN_002864a8(pad) != 0) pressed = true;
                else {
                    bool lr = false;
                    if (FUN_004776f0() == 0) {
                        lr = (*(s16*)((u8*)pad + 2) != 0 && *(s16*)((u8*)pad + 0x32) == 0);
                    } else {
                        lr = ((*(s16*)((u8*)pad + 0x12) != 0 && *(s16*)((u8*)pad + 0x42) == 0) ||
                              (*(s16*)((u8*)pad + 0x14) != 0 && *(s16*)((u8*)pad + 0x44) == 0));
                    }
                    bool ud = false;
                    if (FUN_004776f0() == 0) {
                        ud = (*(s16*)((u8*)pad + 4) != 0 && *(s16*)((u8*)pad + 0x34) == 0);
                    } else {
                        ud = ((*(s16*)((u8*)pad + 0x16) != 0 && *(s16*)((u8*)pad + 0x46) == 0) ||
                              (*(s16*)((u8*)pad + 0x18) != 0 && *(s16*)((u8*)pad + 0x48) == 0));
                    }
                    if (lr || ud) pressed = true;
                }
                if (pressed) {
                    FUN_00392f10(ped);
                    if (*(s32*)(p + 0x8A4) == 0x11 || *(s32*)(p + 0x8A4) == 0x12) {
                        FUN_003bc8f8(ped);
                    }
                }
            }
            FUN_00233920(ped, pad);
            FUN_00231c20(ped);
        }
        goto after_switch;

    case 0x2B:
        if (pad != NULL) FUN_00232de8(ped, pad);
        if (*(u64*)(p + 0x1C8) & 0x1000ULL) {
            u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 0x88);
            if (assoc != NULL && *(f32*)(*(u8**)(assoc + 0x20) + 0x20) <= *(f32*)(assoc + 0x28)) {
                FUN_00215868(1.0f, ped, *(void**)(p + 0x50), 0, 0x8C);
            }
        }
        if (!(*(u64*)(p + 0x1C8) & 0x2000ULL)) return;
        break;

    case 0x2C:
        if (pad != NULL) {
            FUN_00232de8(ped, pad);
            goto after_switch;
        }
        goto after_fire;

    case 0x2D:
    case 0x2E:
    case 0x34:
    case 0x35:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
        FUN_0023a320(ped, 0);
        goto after_switch;

    case 0x41:
        if (*(s32*)(p + 0x8C8) == 0x3C && FUN_00219438(ped) != 0) {
            FUN_00301500(ped);
        }
    default:
        break;
    }

after_switch:
    if (pad != NULL && (FUN_001fda78(ped) != 0 || *(s32*)(p + 0x8C4) == 0x32) && *(s32*)(p + 0x8C4) != 0x24) {
        FUN_00237048(ped, pad);
        FUN_002ce018(p + *(s8*)(p + 0x789) * 0x1C + 0x574, *(s32*)(p + 0x60), ped);
    }

after_fire:
    FUN_00237818(ped);
    if (pad != NULL) {
        u8* cam = D_006F4540 + (u32)D_006F4520 * 0x270;
        if (*(s16*)cam == 4 && *(s32*)(cam + 0x74) == 0) {
            *(s32*)(p + 0x6C8) = 0;
            f32 ang = (-*(f32*)(cam + 0x10) == 0.0f && *(f32*)(cam + 0x14) == 0.0f)
                ? 0.0f
                : FUN_0044a648(-*(f32*)(cam + 0x10), *(f32*)(cam + 0x14));
            f32 targetRot = FUN_00369178(ang);
            s32 st = *(s32*)(p + 0x8C4);
            f32 diff = targetRot - *(f32*)(p + 0x8E0);
            if (diff < 0.0f) diff = -diff;
            if (st == 0x10 || st == 0x11 || st == 0x3D || st == 0x3F) {
                FUN_001f0e48(ped);
            } else if (diff > 0.5235988f && diff < 5.759587f) {
                if (diff > 2.617994f && diff < 3.6651917f) {
                    f32 r1 = FUN_00369178(*(f32*)(p + 0x8E0) - 2.617994f);
                    f32 r2 = FUN_00369178(*(f32*)(p + 0x8E0) + 2.617994f);
                    f32 aim = *(f32*)(p + 0x6B8);
                    f32 d1 = r1 - aim; if (d1 < 0.0f) d1 = -d1;
                    f32 d2 = r2 - aim; if (d2 < 0.0f) d2 = -d2;
                    targetRot = (aim == 999999.0f || d1 < d2) ? r1 : r2;
                }
                FUN_001f0cb0(targetRot, ped, 1, 0, 0);
                s32 steps = FUN_0030c984(D_004CD110 * 20.0f);
                FUN_00203a70(ped, FUN_0030c984((f32)steps * 5.0f));
            } else {
                FUN_001f0e48(ped);
            }
        }
    }

    if (*(s32*)(p + 0x8D4) == 5 && (*(u64*)(p + 0x1C8) & 0x10)) {
        FUN_001f0e48(ped);
        FUN_00203a70(ped, 0xFA);
    }

    f32 vx = *(f32*)(p + 0x140);
    f32 vy = *(f32*)(p + 0x144);
    if (sqrtf(vx * vx + vy * vy) < 0.1f) {
        if (*(u32*)(p + 0xCD8) == 0) {
            *(u32*)(p + 0xCD8) = D_004CD104 + 500;
        } else if (*(u32*)(p + 0xCD8) < D_004CD104) {
            *(u64*)(p + 0xCC8) |= 0x40000000000ULL;
        }
    } else {
        *(u32*)(p + 0xCD8) = 0;
        *(u64*)(p + 0xCC8) &= ~0x40000000000ULL;
    }

    if (D_00486F78 != 0 && ped == FUN_0024a430()) {
        if (FUN_002864a8(FUN_002852a8(0)) == 0) {
            D_00486F78 = 0;
        }
    }

    s32 curSt = *(s32*)(p + 0x8C4);
    if (curSt == 0xC || *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x57C) == 1 || curSt == 0x10) {
        *(u32*)(p + 0xCC4) = D_004CD104;
    }
    if (!(*(u64*)(p + 0x48) & 0x80000ULL)) {
        FUN_003c3250(ped);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00230640);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00231a80(void* ped) {
    u8* p = (u8*)ped;
    s32 anims[6];
    for (s32 i = 0; i < 6; i++) {
        anims[i] = ((s32*)D_004AD898)[i];
    }
    for (s32 i = 0; i < 6; i++) {
        u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), anims[i]);
        if (assoc != NULL && (*(s32*)(p + 0x308) != 0 || anims[i] != 0x2C)) {
            if (D_0048F048 == NULL) {
                FUN_0046fe00();
            }
            u8* def = (u8*)FUN_00224f98(D_0048F048, *(s32*)(p + 0x308), anims[i]);
            char* s1 = (char*)(*(u8**)(assoc + 0x20) + 4);
            char* s2 = (char*)(*(u8**)(def + 0x20) + 4);
            bool diff = false;
            while (*s1 != '\0') {
                if (*s1 != *s2) {
                    diff = true;
                    break;
                }
                s1++;
                s2++;
            }
            if (!diff && *s2 != '\0') diff = true;
            if (diff) {
                u8* newAssoc = (u8*)FUN_00215928(ped, *(void**)(p + 0x50), *(s32*)(p + 0x308), anims[i]);
                *(u32*)(newAssoc + 0x24) = *(u32*)(assoc + 0x24);
                *(u32*)(newAssoc + 0x10) = *(u32*)(assoc + 0x10);
                *(f32*)(assoc + 0x24) = -1000.0f;
                *(u32*)(assoc + 8) |= 4;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00231a80);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00231c20(void* ped) {
    u8* p = (u8*)ped;
    if (FUN_0023ae08(ped) != 0) {
        return;
    }
    u64 f1d0 = *(u64*)(p + 0x1D0);
    if ((f1d0 & 0x3800000000000000ULL) != 0) {
        *(f32*)(p + 0xC64) = 0.0f;
        s32 cnt = (s32)((u32)(f1d0 >> 0x3B) & 7) - 1;
        *(u64*)(p + 0x1D0) = (f1d0 & 0xC7FFFFFFFFFFFFFFULL) | ((u64)(cnt & 7) << 0x3B);
    }

    u32 bSprintNotFinished = 0;
    u8* walkAssoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 2);
    u8* runAssoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 4);
    u8* sprintAssoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 5);
    u8* runStopAssoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 7);
    u8* idleAssoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 6);
    if (runStopAssoc != NULL) {
        bSprintNotFinished = (*(u32*)(runStopAssoc + 8) & 1) ^ 1;
    }
    if (idleAssoc == NULL) {
        idleAssoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 0x2C);
    }
    u8* startWalkL = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 8);
    u8* startWalkR = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 9);

    if (*(u64*)(p + 0x1C8) & 0x400000000000000ULL) {
        if (walkAssoc != NULL) FUN_0018eb70(0.0f, walkAssoc);
        if (runAssoc != NULL) FUN_0018eb70(0.0f, runAssoc);
        if (sprintAssoc != NULL) FUN_0018eb70(0.0f, sprintAssoc);
        *(u64*)(p + 0x1C8) &= ~0x400000000000000ULL;
    }

    if (idleAssoc == NULL) {
        idleAssoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 0xC);
        if (idleAssoc == NULL) {
            idleAssoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 0xD9);
        }
    }

    s32 bMove = 0;
    if ((startWalkL == NULL || !(*(u32*)(startWalkL + 8) & 1)) &&
        (startWalkR == NULL || !(*(u32*)(startWalkR + 8) & 1))) {
        if ((startWalkL == NULL || *(f32*)(startWalkL + 0x24) < 0.0f) &&
            (startWalkR == NULL || *(f32*)(startWalkR + 0x24) < 0.0f)) {
            if (*(f32*)(p + 0xC64) == 0.0f) {
                if (sprintAssoc == NULL) {
                    f32 stamina = *(f32*)(p + 0xCD0);
                    if (idleAssoc == NULL) {
                        bool bTired = false;
                        if (stamina < 0.0f && !(*(u64*)(p + 0x1C8) & 0x100ULL)) {
                            CVectorPad pos = *(CVectorPad*)(p + 0x30);
                            if (FUN_00197908(0.5f, &pos, 0, 1, 0, 0, 0, 0, 0) == NULL &&
                                !(*(u64*)(p + 0xE8) & 0x10000000000ULL)) {
                                bTired = (*(s32*)(p + 0x8C4) != 0x11);
                            }
                        }
                        if (bTired) {
                            idleAssoc = (u8*)FUN_00215868(4.0f, ped, *(void**)(p + 0x50), 0, 0xC);
                        } else {
                            idleAssoc = (u8*)FUN_00215868(4.0f, ped, *(void**)(p + 0x50), *(s32*)(p + 0x308), 6);
                        }
                        *(u32*)(p + 0x8D0) = D_004CD104 + (s32)((FUN_00443bc8(FUN_00408058(), 0x5DC) << 1) >> 32) + 0x9C4;
                        stamina = *(f32*)(p + 0xCD0);
                    }
                    if (stamina > 0.0f || (*(u64*)(p + 0x1C8) & 0x100ULL)) {
                        if (*(s16*)(idleAssoc + 0x30) == 0xC) {
                            idleAssoc = (u8*)FUN_00215868(4.0f, ped, *(void**)(p + 0x50), *(s32*)(p + 0x308), 6);
                            goto after_idle;
                        }
                    }
                    if (*(s32*)(p + 0x8C4) != 0x11) {
                        bool bTired = false;
                        if (stamina < 0.0f && !(*(u64*)(p + 0x1C8) & 0x100ULL) && *(s16*)(idleAssoc + 0x30) != 0xC) {
                            CVectorPad pos = *(CVectorPad*)(p + 0x30);
                            if (FUN_00197908(0.5f, &pos, 0, 1, 0, 0, 0, 0, 0) == NULL &&
                                !(*(u64*)(p + 0xE8) & 0x10000000000ULL)) {
                                bTired = true;
                            }
                        }
                        if (bTired) {
                            idleAssoc = (u8*)FUN_00215868(4.0f, ped, *(void**)(p + 0x50), 0, 0xC);
                        } else {
                            s16 expectedId = ((*(u64*)(p + 0xE8) >> 0x28) & 1) ? 0xFA : 6;
                            if (*(s16*)(idleAssoc + 0x30) != expectedId ||
                                (*(s32*)(p + 0x8C4) == 0x11 && *(s16*)(idleAssoc + 0x30) != 0x2C)) {
                                idleAssoc = (u8*)FUN_00215868(4.0f, ped, *(void**)(p + 0x50), *(s32*)(p + 0x308), 6);
                            }
                        }
                    }
                after_idle:
                    FUN_001ef918(ped, 1);
                    if (runStopAssoc != NULL && *(f32*)(runStopAssoc + 0x24) == 0.0f && *(f32*)(runStopAssoc + 0x10) == 1.0f &&
                        idleAssoc != NULL && *(f32*)(idleAssoc + 0x10) == 0.0f && *(f32*)(idleAssoc + 0x24) == 0.0f) {
                        bMove = 1;
                    }
                } else {
                    bMove = 1;
                }
            } else {
                bMove = 1;
            }
        } else {
            if (startWalkL != NULL) {
                *(u32*)(startWalkL + 8) |= 4;
                *(f32*)(startWalkL + 0x10) = 1.0f;
                *(f32*)(startWalkL + 0x24) = -8.0f;
            } else if (startWalkR != NULL) {
                *(u32*)(startWalkR + 8) |= 4;
                *(f32*)(startWalkR + 0x10) = 1.0f;
                *(f32*)(startWalkR + 0x24) = -8.0f;
            }
            FUN_00210720(ped);
            if (idleAssoc == NULL) {
                bool bTired = false;
                if (*(f32*)(p + 0xCD0) < 0.0f && !(*(u64*)(p + 0x1C8) & 0x100ULL)) {
                    CVectorPad pos = *(CVectorPad*)(p + 0x30);
                    if (FUN_00197908(0.5f, &pos, 0, 1, 0, 0, 0, 0, 0) == NULL &&
                        !(*(u64*)(p + 0xE8) & 0x10000000000ULL)) {
                        bTired = true;
                    }
                }
                if (bTired) {
                    idleAssoc = (u8*)FUN_00215868(8.0f, ped, *(void**)(p + 0x50), 0, 0xC);
                } else {
                    idleAssoc = (u8*)FUN_00215868(8.0f, ped, *(void**)(p + 0x50), *(s32*)(p + 0x308), 6);
                }
                *(u32*)(p + 0x8D0) = D_004CD104 + (s32)((FUN_00443bc8(FUN_00408058(), 0x5DC) << 1) >> 32) + 0x9C4;
            }
            *(f32*)(idleAssoc + 0x10) = 0.0f;
            *(f32*)(idleAssoc + 0x24) = 8.0f;
        }
    }

    if (bMove != 0) {
        if (idleAssoc != NULL) {
            if (runStopAssoc == NULL) {
                runStopAssoc = (u8*)FUN_00215928(ped, *(void**)(p + 0x50), *(s32*)(p + 0x308), 7);
            } else {
                *(f32*)(runStopAssoc + 0x24) = 0.0f;
                *(f32*)(runStopAssoc + 0x10) = 1.0f;
            }
            if (walkAssoc != NULL) FUN_0018eb70(0.0f, walkAssoc);
            if (runAssoc != NULL) FUN_0018eb70(0.0f, runAssoc);
            FUN_0018ed00(idleAssoc);
            u8* tired = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 0xC);
            if (tired != NULL || (tired = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 0xD9)) != NULL) {
                FUN_0018ed00(tired);
            }
            if (sprintAssoc != NULL) {
                FUN_0018e610(sprintAssoc, 3);
                sprintAssoc = NULL;
            }
            FUN_001ef918(ped, 2);
        }
        if (startWalkL != NULL) {
            FUN_0018e610(startWalkL, 3);
            FUN_00210720(ped);
        }
        if (startWalkR != NULL) {
            FUN_0018e610(startWalkR, 3);
            FUN_00210720(ped);
        }
        if (walkAssoc == NULL) {
            walkAssoc = (u8*)FUN_00215928(ped, *(void**)(p + 0x50), *(s32*)(p + 0x308), 2);
            *(f32*)(walkAssoc + 0x10) = 0.0f;
        }
        if (runAssoc == NULL) {
            runAssoc = (u8*)FUN_00215928(ped, *(void**)(p + 0x50), *(s32*)(p + 0x308), 4);
            *(f32*)(runAssoc + 0x10) = 0.0f;
        }
        if (bSprintNotFinished == 0) {
            if (runStopAssoc != NULL) {
                FUN_0018e610(runStopAssoc, 3);
            }
            runStopAssoc = NULL;
            *(u32*)(walkAssoc + 8) |= 1;
            *(u32*)(runAssoc + 8) |= 1;
        }
        if (*(s32*)(p + 0x8D4) == 5) {
            if (*(f32*)(p + 0xCD0) < 0.0f &&
                (*(f32*)(p + 0xCD0) <= -100.0f || sprintAssoc == NULL || *(f32*)(sprintAssoc + 0x24) < 0.0f)) {
                FUN_001ef918(ped, 1);
            }
            if (runStopAssoc != NULL) {
                FUN_001ef918(ped, 1);
            }
        }
        if (sprintAssoc != NULL) {
            if (*(s32*)(p + 0x8D4) == 5 && *(f32*)(p + 0xC64) >= 0.4f) {
                goto handle_run_stop;
            }
            f32 blend = *(f32*)(sprintAssoc + 0x10);
            if (blend == 0.0f) {
                *(f32*)(sprintAssoc + 0x24) = -1000.0f;
                *(u32*)(sprintAssoc + 8) |= 4;
            } else {
                if (*(f32*)(sprintAssoc + 0x24) < 0.0f && blend < 0.8f) {
                    if (*(f32*)(p + 0xC64) < 1.0f) {
                        *(f32*)(sprintAssoc + 0x24) = -8.0f;
                        *(f32*)(runAssoc + 0x24) = 8.0f;
                    }
                    goto after_anim_update;
                }
                if (*(f32*)(p + 0xC64) < 0.4f) {
                    s32 stopId = (*(f32*)(sprintAssoc + 0x28) / *(f32*)(*(u8**)(sprintAssoc + 0x20) + 0x20) < 0.5f) ? 8 : 9;
                    u8* stopAssoc = (u8*)FUN_00215928(ped, *(void**)(p + 0x50), 0, stopId);
                    *(f32*)(stopAssoc + 0x10) = 1.0f;
                    FUN_0018ecd0(stopAssoc, (void*)FUN_00210770, ped);
                    *(s32*)(p + 0x8E8) = 0;
                    *(f32*)(sprintAssoc + 0x24) = -1000.0f;
                    *(u32*)(sprintAssoc + 8) |= 4;
                    *(u32*)(walkAssoc + 8) &= ~1;
                    *(u32*)(runAssoc + 8) &= ~1;
                    *(f32*)(walkAssoc + 0x10) = 0.0f;
                    *(f32*)(runAssoc + 0x10) = 0.0f;
                    *(f32*)(walkAssoc + 0x24) = 0.0f;
                    *(f32*)(runAssoc + 0x24) = 0.0f;
                } else if (*(f32*)(sprintAssoc + 0x24) >= 0.0f) {
                    *(u32*)(sprintAssoc + 8) |= 4;
                    *(f32*)(sprintAssoc + 0x24) = -1.0f;
                    *(f32*)(runAssoc + 0x24) = 1.0f;
                }
            }
        } else {
        handle_run_stop:
            if (runStopAssoc == NULL) {
                if (*(s32*)(p + 0x8D4) == 5) {
                    if (sprintAssoc == NULL) {
                        *(f32*)(walkAssoc + 0x10) = 0.0f;
                        *(f32*)(runAssoc + 0x10) = 1.0f;
                        sprintAssoc = (u8*)FUN_00215868(2.0f, ped, *(void**)(p + 0x50), *(s32*)(p + 0x308), 5);
                    } else if (*(f32*)(sprintAssoc + 0x24) < 0.0f) {
                        *(f32*)(sprintAssoc + 0x24) = 2.0f;
                        *(f32*)(runAssoc + 0x24) = -2.0f;
                    }
                    FUN_00232a40(ped);
                    goto after_anim_update;
                }
                f32 speed = *(f32*)(p + 0xC64);
                s32 moveState;
                if (speed < 1.0f) {
                    *(f32*)(walkAssoc + 0x10) = 1.0f;
                    *(f32*)(runAssoc + 0x10) = 0.0f;
                    moveState = 2;
                } else if (speed >= 2.0f) {
                    *(f32*)(walkAssoc + 0x10) = 0.0f;
                    *(f32*)(runAssoc + 0x10) = 1.0f;
                    *(f32*)(walkAssoc + 0x24) = 0.0f;
                    *(f32*)(runAssoc + 0x24) = 0.0f;
                    FUN_001ef918(ped, 4);
                    goto after_anim_update;
                } else {
                    *(f32*)(walkAssoc + 0x10) = 2.0f - speed;
                    *(f32*)(runAssoc + 0x10) = speed - 1.0f;
                    moveState = 4;
                }
                *(f32*)(walkAssoc + 0x24) = 0.0f;
                *(f32*)(runAssoc + 0x24) = 0.0f;
                FUN_001ef918(ped, moveState);
            } else {
                *(u32*)(walkAssoc + 8) &= ~1;
                *(u32*)(runAssoc + 8) &= ~1;
                *(f32*)(walkAssoc + 0x10) = 0.0f;
                *(f32*)(runAssoc + 0x10) = 0.0f;
            }
        }
    }

after_anim_update:
    if (!(*(u64*)(p + 0xCC8) & 0x80000000000ULL)) {
        if (sprintAssoc != NULL) {
            if (*(s16*)(D_006F4540 + (u32)D_006F4520 * 0x270) == 0xF) {
                *(f32*)(sprintAssoc + 0x2C) = 0.7f;
            } else {
                *(f32*)(sprintAssoc + 0x2C) = 1.0f;
            }
        }
    } else if (*(u32*)(p + 0xC88) < D_004CD104) {
        *(u64*)(p + 0xCC8) &= ~0x80000000000ULL;
        D_004CD168 = 1.0f;
        if (runStopAssoc != NULL) *(f32*)(runStopAssoc + 0x2C) = 1.0f;
        if (walkAssoc != NULL) *(f32*)(walkAssoc + 0x2C) = 1.0f;
        if (runAssoc != NULL) *(f32*)(runAssoc + 0x2C) = 1.0f;
        if (sprintAssoc != NULL) *(f32*)(sprintAssoc + 0x2C) = 1.0f;
    } else {
        D_004CD168 = 0.33333334f;
        if (runStopAssoc != NULL) *(f32*)(runStopAssoc + 0x2C) = 2.0f;
        if (walkAssoc != NULL) *(f32*)(walkAssoc + 0x2C) = 2.0f;
        if (runAssoc != NULL) *(f32*)(runAssoc + 0x2C) = 2.0f;
        if (sprintAssoc != NULL) *(f32*)(sprintAssoc + 0x2C) = 2.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00231c20);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00232a40(void* ped) {
    u8* p = (u8*)ped;
    if (*(f32*)(p + 0xCD0) > -100.0f) {
        if (*(s32*)(D_004E4A78 + (u32)D_004CD128 * 0x190) == 0 &&
            !(*(u64*)(p + 0xCC8) & 0x80000000000ULL)) {
            *(f32*)(p + 0xCD0) -= D_004CD110 * 0.5f;
            *(f32*)(p + 0xCD4) += D_004CD110 * 0.5f;
        }
    }
    if (*(f32*)(p + 0xCD4) >= 500.0f) {
        *(f32*)(p + 0xCD4) = 0.0f;
        if (*(f32*)(p + 0xC68) < 2000.0f) {
            *(f32*)(p + 0xC68) += 10.0f;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232a40);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00232b28(f32 rate, void* ped) {
    u8* p = (u8*)ped;
    if (D_00481CD8 != 0) {
        rate = rate / ((f32)D_00481CD8 * 5.0f);
    }
    if (*(f32*)(p + 0xCD0) < *(f32*)(p + 0xC68)) {
        *(f32*)(p + 0xCD0) += rate * D_004CD110 * 0.5f;
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232b28);
#endif

#ifdef NON_MATCHING
extern "C" f32 FUN_00232b90(void* ped) {
    u8* p = (u8*)ped;
    if (*(s32*)(p + 0x8C4) == 0x10) {
        if (*(s32*)(p + 0x820) == 0) {
            s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
            u8* wInfo = FUN_00407120(wt);
            switch (wt) {
            case 3:
            case 4:
            case 6:
                {
                    s32 anim = FUN_00476098(wInfo, 0x2000) ? 0xD7 : (FUN_00476098(wInfo, 0x80000) ? 0xDA : 0);
                    if (anim != 0 && FUN_002159a8(ped, *(void**)(p + 0x50), anim) != NULL) {
                        return 0.01785f;
                    }
                }
                return -1.0f;
            case 0xB:
                if (FUN_00476098(wInfo, 0x100000)) {
                    if (FUN_002159a8(ped, *(void**)(p + 0x50), 0xD8) != NULL) {
                        return 0.02454369f;
                    }
                }
                {
                    s32 anim = FUN_00476098(wInfo, 0x2000) ? 0xD7 : (FUN_00476098(wInfo, 0x80000) ? 0xDA : 0);
                    if (anim != 0 && FUN_002159a8(ped, *(void**)(p + 0x50), anim) != NULL) {
                        return 0.01785f;
                    }
                }
                return 0.03926991f;
            case 0x21:
                return 0.03926991f;
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x17:
            case 0x19:
            case 0x1B:
            case 0x1C:
            case 0x1D:
                return 0.02805f;
            case 0x22:
            case 0x23:
            case 0x25:
                return 0.01785f;
            default:
                return -1.0f;
            }
        }
    }
    if (*(u64*)(p + 0x1C8) & 0x200000000000ULL) {
        return 0.02805f;
    }
    return -1.0f;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232b90);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00232de8(void* ped, void* pad) {
    u8* p = (u8*)ped;
    bool bStop = false;
    f32 maxSpeed = FUN_00232b90(ped);
    f32 camAngle = D_006F4CB8;
    f32 stickX = (f32)FUN_00285690(pad);
    f32 stickY = (f32)FUN_002857e8(pad);
    if (FUN_0023a538(ped) != 0) {
        stickX = 0.0f;
        stickY = 0.0f;
    }
    f32 moveSpeed;
    if (maxSpeed > 0.0f && stickY > 0.0f) {
        moveSpeed = 0.0f;
        bStop = true;
    } else {
        moveSpeed = sqrtf(stickX * stickX + stickY * stickY) * 0.016666668f;
    }
    if (moveSpeed > 0.0f || bStop) {
        if (*(u64*)(p + 0x1D0) & 0x4000000000000ULL) {
            *(u64*)(p + 0x1D0) &= ~0x4000000000000ULL;
            return;
        }
        f32 ang = FUN_0044a648(-stickX, -stickY);
        f32 rot = FUN_00369178(ang - camAngle);
        if (maxSpeed > 0.0f) {
            *(f32*)(p + 0x8E4) = *(f32*)(p + 0x8E0) - stickX * maxSpeed * 0.0078125f * D_004CD110;
        } else {
            *(f32*)(p + 0x8E4) = rot;
        }
        if (D_004CD110 * 0.07f < moveSpeed - *(f32*)(p + 0xC64)) {
            *(f32*)(p + 0xC64) += D_004CD110 * 0.07f;
        } else {
            *(f32*)(p + 0xC64) = moveSpeed;
        }
    } else {
        *(f32*)(p + 0xC64) = 0.0f;
    }

    s32 st = *(s32*)(p + 0x8C4);
    if (st == 0x2B || st == 0x2C) {
        u64 f1c8 = *(u64*)(p + 0x1C8);
        if (!(f1c8 & 0x1000ULL)) {
            if (f1c8 & 0x2000ULL) {
                *(f32*)(p + 0xC64) = 0.0f;
            }
        } else if (((*(u64*)(p + 0x48) >> 9) & 1) && !(*(u64*)(p + 0x1D0) & 2ULL) &&
                   (!(f1c8 & 0x8000ULL) || *(f32*)(p + 0x128) > 0.6f) &&
                   *(f32*)(p + 0x108) < D_004CD110 * 0.02f) {
            f32 vx = *(f32*)(p + 0x140);
            f32 vy = *(f32*)(p + 0x144);
            f32 vz = *(f32*)(p + 0x148);
            if (vx * vx + vy * vy + vz * vz < 0.010000001f) {
                f32 s = FUN_0044a2d0(*(f32*)(p + 0x8E0) * 0.9999956f);
                f32 c = FUN_0044a0e0(*(f32*)(p + 0x8E0) * 0.9999956f);
                FUN_00347d20(-s * 3.0f, c * 3.0f, 0.05f, ped);
            }
        }
    }

    if (*(s32*)(p + 0x8C4) == 0x24) {
        FUN_00231c20(ped);
    } else {
        FUN_00233920(ped, pad);
        if (FUN_0023ad18(ped) == 0 && FUN_00123578(D_00481960, ped) != 0) {
            FUN_00231c20(ped);
        }
        FUN_00233278(ped, pad);
        f32 minVx = (-2100.0f - *(f32*)(p + 0x30)) * 0.01f;
        f32 maxVx = (1550.0f - *(f32*)(p + 0x30)) * 0.01f;
        f32 minVy = (-1900.0f - *(f32*)(p + 0x34)) * 0.01f;
        f32 maxVy = (1900.0f - *(f32*)(p + 0x34)) * 0.01f;
        f32 vx = *(f32*)(p + 0x140);
        f32 vy = *(f32*)(p + 0x144);
        if (vx > maxVx) vx = maxVx;
        if (vx < minVx) vx = minVx;
        if (vy > maxVy) vy = maxVy;
        if (vy < minVy) vy = minVy;
        CVectorPad clamped;
        clamped.x = vx;
        clamped.y = vy;
        clamped.z = *(f32*)(p + 0x148);
        clamped.pad = *(f32*)(p + 0x14C);
        FUN_003562c0(ped, &clamped);
        if (*(s32*)(p + 0x8C4) == 1) {
            FUN_002333c0(ped, pad);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232de8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00233278(void* ped, void* pad) {
    u8* p = (u8*)ped;
    if (((*(u64*)(p + 0xCC8) >> 0x33) & 1) || *(s32*)(p + 0x8C4) == 0x11) return;
    u64 fe8 = *(u64*)(p + 0xE8);
    if (*(u64*)(p + 0x1C8) & 0x1000ULL) return;
    u32* wInfo = (u32*)FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    if ((*wInfo & 0x200) && !((fe8 >> 0x28) & 1)) return;
    if (FUN_00286050(pad) == 0) return;
    s32 st = *(s32*)(p + 0x8C4);
    if (st == 0x2B || st == 0x2C) return;

    FUN_001d1930(ped);
    FUN_0023a320(ped, 0);
    if (p[0xCC9] != 0 && *(s32*)(p + 0xC74) != 0) {
        FUN_00209cd0(ped, *(s32*)(p + 0xC74), 1);
        *(s32*)(p + 0xC74) = 0;
        p[0xCC9] = 0;
    } else {
        s32 out[8];
        bool ok = true;
        if ((fe8 >> 0x28) & 1) {
            FUN_002159e8(ped, out);
            if (out[0] == 0) ok = false;
        }
        if (ok) {
            FUN_00212290(ped);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233278);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_002333c0(void* ped, void* pad) {
    u8* p = (u8*)ped;
    if (D_006F4D14 != 0 || (*(u64*)(p + 0x1C8) & 0x200000000000ULL)) {
        *(u32*)((u8*)pad + 0xB4) = D_004CD104;
        return;
    }
    s32 anims[5][2];
    for (s32 i = 0; i < 5; i++) {
        anims[i][0] = ((s32*)D_004AD940)[i * 2];
        anims[i][1] = ((s32*)D_004AD940)[i * 2 + 1];
    }
    if (D_0048F048 == NULL) FUN_0046fe00();
    u8* animBlock = *(u8**)(*(u8**)(D_0048F048 + 0xC) + 0x10140) + D_00486F70 * 0x30;
    s32 idleTime = FUN_002838e8(pad);
    u32 wt = *(u32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
    bool bFound = false;
    if (idleTime >= 0x7531 && (wt < 2 || wt == 0xC || wt == 0xD || wt == 0xE)) {
        FUN_003cbb98(D_00486F70, 1);
        if (*(s32*)(animBlock + 0x14) == 0) return;
        u32* assoc = (u32*)FUN_001566e0(*(void**)(p + 0x50));
        while (assoc != NULL) {
            if (D_0048F048 == NULL) FUN_0046fe00();
            s32 id = (s32)(assoc[8] - *(u32*)(*(u8**)(D_0048F048 + 0xC) + 0x1013C)) / 0x28;
            if (id >= *(s32*)(animBlock + 0x1C) && id < *(s32*)(animBlock + 0x1C) + *(s32*)(animBlock + 0x20)) {
                bFound = true;
                break;
            }
            assoc = (u32*)assoc[0];
        }
        if (bFound) return;
        if (*(u64*)(p + 0x1C8) & 0x90ULL) return;
        if (idleTime - D_00486F84 < 0x61A9) return;
        if (*(u64*)(p + 0xE8) & 0x10000000000ULL) {
            D_00486F84 = idleTime;
            return;
        }
        s32 idx;
        for (s32 tries = 0; tries <= 10; tries++) {
            idx = (s32)((FUN_00443bc8(FUN_00408058(), 5) << 1) >> 32);
            if (D_00486F88 != idx) break;
        }
        u8* newAssoc = (u8*)FUN_00215868(8.0f, ped, *(void**)(p + 0x50), anims[idx][1], anims[idx][0]);
        *(u32*)(newAssoc + 8) |= 0x200;
        D_00486F84 = idleTime;
        D_00486F88 = idx;
        return;
    }
    if (*(s32*)(animBlock + 0x14) == 0) {
        D_00486F84 = 0;
    } else {
        u32* assoc = (u32*)FUN_001566e0(*(void**)(p + 0x50));
        while (assoc != NULL) {
            if (assoc[2] & 0x200) {
                *(f32*)&assoc[9] = -8.0f;
                bFound = true;
            }
            assoc = (u32*)assoc[0];
        }
        if (!bFound) {
            FUN_003cbc88(D_00486F70);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002333c0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00233728(void* ped, void* pad) {
    u8* p = (u8*)ped;
    f32 sx = (f32)FUN_00285690(pad);
    f32 sy = (f32)FUN_002857e8(pad);
    f32 ang = FUN_003690b0(0.0f, 0.0f, -sx, sy);
    f32 mag = sqrtf(sx * sx + sy * sy);
    if (mag > 0.0f) {
        *(f32*)(p + 0x8E4) = ang * 0.017453294f - D_006F4CB8;
        if (FUN_00286580(pad) != 0 && mag > 60.0f) {
            *(u64*)(p + 0x1C8) &= ~4ULL;
        }
    }
    typedef u8* (*GetIntelFn)(void*);
    typedef u32 (*GetTypeFn)(void*);
    u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
    u32 pt = ((GetTypeFn)(*(void**)(*(u8**)(intel + 0x28) + 8)))(intel);
    if (pt == D_00481960[0x1C]) {
        u32* wInfo = (u32*)FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
        if ((!(*wInfo & 0x200) || ((*(u64*)(p + 0xE8) >> 0x28) & 1)) && FUN_00286050(pad) != 0) {
            if (p[0xCC9] != 0 && *(s32*)(p + 0xC74) != 0) {
                FUN_00209cd0(ped, *(s32*)(p + 0xC74), 1);
                *(s32*)(p + 0xC74) = 0;
                p[0xCC9] = 0;
                return;
            }
            s32 out[8];
            bool ok = true;
            if (*(u64*)(p + 0xE8) & 0x10000000000ULL) {
                FUN_002159e8(ped, out);
                if (out[0] == 0) ok = false;
            }
            if (ok) {
                FUN_00212290(ped);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233728);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00233920(void* ped, void* pad) {
    u8* p = (u8*)ped;
    u32* wInfo = (u32*)FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    if (!(*wInfo & 0x200) && FUN_00286580(pad) != 0) {
        u8* ground = *(u8**)(p + 0x514);
        if (ground != NULL && (*(u64*)(ground + 0xE8) & 0xC00000000ULL) == 0x400000000ULL) {
            return;
        }
        if (!(*(u64*)(p + 0x1D8) & 0x80ULL)) {
            FUN_001ef918(ped, 5);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233920);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_002339d0(void* ped, void* pad) {
    u8* p = (u8*)ped;
    f32 camAngle = D_006F4CB8;
    f32 sx = (f32)FUN_00285690(pad);
    f32 sy = (f32)FUN_002857e8(pad);
    f32 moveSpeed = sqrtf(sx * sx + sy * sy) * 0.016666668f;
    if (moveSpeed > 0.0f) {
        *(f32*)(p + 0x8E4) = FUN_00369178(-camAngle);
        if (D_004CD110 * 0.07f < moveSpeed - *(f32*)(p + 0xC64)) {
            *(f32*)(p + 0xC64) += D_004CD110 * 0.07f;
        } else {
            *(f32*)(p + 0xC64) = moveSpeed;
        }
    } else {
        *(f32*)(p + 0xC64) = 0.0f;
    }

    s32 st = *(s32*)(p + 0x8C4);
    if (st == 0x2B || st == 0x2C) {
        u64 f1c8 = *(u64*)(p + 0x1C8);
        if (!(f1c8 & 0x1000ULL)) {
            if (f1c8 & 0x2000ULL) {
                *(f32*)(p + 0xC64) = 0.0f;
            }
        } else if (((*(u64*)(p + 0x48) >> 9) & 1) && !(*(u64*)(p + 0x1D0) & 2ULL) &&
                   (!(f1c8 & 0x8000ULL) || *(f32*)(p + 0x128) > 0.6f) &&
                   *(f32*)(p + 0x108) < D_004CD110 * 0.02f) {
            f32 vx = *(f32*)(p + 0x140);
            f32 vy = *(f32*)(p + 0x144);
            f32 vz = *(f32*)(p + 0x148);
            if (vx * vx + vy * vy + vz * vz < 0.010000001f) {
                f32 s = FUN_0044a2d0(*(f32*)(p + 0x8E0) * 0.9999956f);
                f32 c = FUN_0044a0e0(*(f32*)(p + 0x8E0) * 0.9999956f);
                FUN_00347d20(-s * 3.0f, c * 3.0f, 0.05f, ped);
            }
        }
    }
    FUN_00233920(ped, pad);
    if (*(s32*)(p + 0x8C4) != 0x11 && FUN_00123578(D_00481960, ped) != 0) {
        FUN_00231c20(ped);
    }
    FUN_00233278(ped, pad);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002339d0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00233c80(void* ped, void* pad) {
    u8* p = (u8*)ped;
    FUN_00237048(ped, pad);
    if (FUN_00286578(pad) != 0) {
        if (!(*(u64*)(p + 0x1C8) & 0x200000000000ULL)) {
            if (*(s32*)(p + 0x8D4) != 5) {
                *(u64*)(p + 0x1C8) |= 0x100000000000ULL;
                FUN_0030a150(ped, 60000, 1);
            }
        }
    }
    if (*(u64*)(p + 0x1C8) & 0x200000000000ULL) {
        if (FUN_00286578(pad) != 0 || *(s32*)(p + 0x8D4) == 5) {
            FUN_0030a468(ped, 1);
            *(u64*)(p + 0x1C8) &= ~0x100000000000ULL;
        }
    }
    if (FUN_002864a8(pad) == 0 && *(s32*)(p + 0x858) == 0 && !(*(u64*)(p + 0xCC8) & 0x20000000000000ULL)) {
        FUN_00392f10(ped);
        FUN_00376b98(D_006F44D0);
        return;
    }
    s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
    if (wt == 0x27) return;
    s32 delay = (wt == 0x1F) ? 0x14D : 0x10A;
    u8* weap = p + *(s8*)(p + 0x789) * 0x1C + 0x574;
    if (FUN_00286180(pad) != 0 && *(u32*)(weap + 0x14) < D_004CD104 && FUN_002d0320(weap) != 0) {
        CVectorPad pos[3];
        pos[0].x = *(f32*)(p + 0x20) * 0.6f + *(f32*)(p + 0x30);
        pos[0].y = *(f32*)(p + 0x24) * 0.6f + *(f32*)(p + 0x34);
        pos[0].z = *(f32*)(p + 0x28) * 0.6f + *(f32*)(p + 0x38);
        pos[1] = pos[0];
        pos[2] = pos[0];
        FUN_002c0f98(weap, ped, pos);
        *(u32*)(p + 0xCC4) = D_004CD104;
    } else {
        u32 t = D_004CD104;
        if ((u32)(*(s32*)(p + 0xCC4) + delay) < t &&
            t - FUN_0030c984(D_004CD110 * 20.0f) < (u32)(*(s32*)(p + 0xCC4) + delay)) {
            FUN_002fa458((f32)*(u32*)(weap + 4), 1.0f, D_00520D60, *(s32*)(p + 0x60), 0x39);
        } else if (FUN_00286180(pad) != 0 && *(u32*)(weap + 0x14) < D_004CD104 && FUN_002d0320(weap) == 0) {
            FUN_002fa808(D_00520D60, 0x3B, 0);
        }
    }
    FUN_002ce018(p + *(s8*)(p + 0x789) * 0x1C + 0x574, *(s32*)(p + 0x60), NULL);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233c80);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00233ff0(void* ped, void* pad) {
    u8* p = (u8*)ped;
    FUN_00237048(ped, pad);
    if (FUN_00286578(pad) != 0) {
        if (!(*(u64*)(p + 0x1C8) & 0x200000000000ULL)) {
            if (*(s32*)(p + 0x8D4) != 5) {
                *(u64*)(p + 0x1C8) |= 0x100000000000ULL;
                FUN_0030a150(ped, 60000, 1);
            }
        }
    }
    if (*(u64*)(p + 0x1C8) & 0x200000000000ULL) {
        if (FUN_00286578(pad) != 0 || *(s32*)(p + 0x8D4) == 5) {
            FUN_0030a468(ped, 1);
            *(u64*)(p + 0x1C8) &= ~0x100000000000ULL;
        }
    }
    if (FUN_002864a8(pad) == 0 && *(s32*)(p + 0x858) == 0 && !(*(u64*)(p + 0xCC8) & 0x20000000000000ULL)) {
        FUN_00392f10(ped);
        FUN_00376b98(D_006F44D0);
    }
    u8* weap = p + *(s8*)(p + 0x789) * 0x1C + 0x574;
    if (*(s32*)(weap + 4) == 0x27) return;
    u32 t = D_004CD104;
    if (FUN_00286148(pad) != 0 && *(u32*)(weap + 0x14) < t) {
        if (*(s32*)(weap + 8) != 3) {
            typedef u8* (*GetIntelFn)(void*);
            typedef s32 (*GetTypeFn)(void*);
            u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
            if (!((*(u32*)(intel + 8) >> 9) & 1) && FUN_00125f78(intel) == 0) {
                u8* intel2 = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
                s32 pt = ((GetTypeFn)(*(void**)(*(u8**)(intel2 + 0x28) + 8)))(intel2);
                if (!((*(u64*)(*(u8**)(D_00481960 + 8) + pt * 0x40 + 0x28) >> 0x22) & 1) &&
                    *(s32*)(p + 0x8C4) != 0x2D && *(s32*)(p + 0x8C4) != 0x2E) {
                    CVectorPad pos[3];
                    pos[0].x = *(f32*)(p + 0x20) * 0.6f + *(f32*)(p + 0x30);
                    pos[0].y = *(f32*)(p + 0x24) * 0.6f + *(f32*)(p + 0x34);
                    pos[0].z = *(f32*)(p + 0x28) * 0.6f + *(f32*)(p + 0x38);
                    pos[1] = pos[0];
                    pos[2] = pos[0];
                    FUN_002c0f98(weap, ped, pos);
                    *(u32*)(p + 0xCC4) = D_004CD104;
                    goto done;
                }
            }
        }
        FUN_002fa808(D_00520D60, 0x3B, 0);
        u8* wInfo = FUN_00407120(*(s32*)(weap + 4));
        *(u32*)(weap + 0x14) = D_004CD104 + *(s32*)(wInfo + 0xC);
    } else if (*(u32*)(weap + 0x14) < t &&
               t - FUN_0030c984(D_004CD110 * 20.0f) < *(u32*)(weap + 0x14) &&
               *(s32*)(weap + 8) != 3) {
        FUN_002fa458((f32)*(u32*)(weap + 4), 1.0f, D_00520D60, *(s32*)(p + 0x60), 0x39);
    }
done:
    FUN_002ce018(weap, *(s32*)(p + 0x60), NULL);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233ff0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_002343e0(void* ped, void* pad) {
    u8* p = (u8*)ped;
    f32 lookX = (f32)FUN_00286928(pad);
    f32 lookY = (f32)FUN_00286a20(pad);
    f32 minPitch = 50.0f;
    f32 maxPitch = 110.0f;
    u8* lockTarget = *(u8**)(p + 0x480);
    bool bLockedVeh = ((*(u64*)(p + 0xCC8) & 0x8000000000000ULL) != 0 && lockTarget != NULL && FUN_00219d50(ped) != 0);
    if (bLockedVeh) {
        lookX *= 1.5f;
        CVectorPad tPos = *(CVectorPad*)(lockTarget + 0x30);
        f32 dx = tPos.x - *(f32*)(p + 0xD00);
        f32 dy = tPos.y - *(f32*)(p + 0xD04);
        f32 dz = tPos.z - *(f32*)(p + 0xD08);
        f32 ax = dx < 0.0f ? -dx : dx;
        f32 ay = dy < 0.0f ? -dy : dy;
        f32 az = dz < 0.0f ? -dz : dz;
        if (ax >= 0.1f || ay >= 0.1f || az >= 0.1f) {
            u8* ent = *(u8**)(p + 0xCF8);
            FUN_00472688(*(f32*)(ent + 0x30) + dx, *(f32*)(ent + 0x34) + dy, *(f32*)(ent + 0x38) + dz, ent);
        }
        minPitch = 70.0f;
        maxPitch = 95.0f;
    } else {
        *(f32*)(p + 0xC64) = 0.0f;
        FUN_001ef918(ped, 1);
        FUN_00231c20(ped);
    }

    u8* aimEnt = *(u8**)(p + 0x858);
    if (aimEnt != NULL && (*(u64*)(p + 0xCC8) & 0x20000000000000ULL)) {
        minPitch = 50.0f;
        maxPitch = 110.0f;
        CVectorPad tPos = *(CVectorPad*)(aimEnt + 0x30);
        f32 dx = tPos.x - *(f32*)(p + 0xD00);
        f32 dy = tPos.y - *(f32*)(p + 0xD04);
        f32 dz = tPos.z - *(f32*)(p + 0xD08);
        u8* ent = *(u8**)(p + 0xCF8);
        FUN_00472688(*(f32*)(ent + 0x30) + dx, *(f32*)(ent + 0x34) + dy, *(f32*)(ent + 0x38) + dz, ent);
    }

    CVectorPad camAimPos;
    FUN_002962d8(&camAimPos, D_006F4540 + (u32)D_006F4520 * 0x270, ped);
    u8* cam = D_006F4540 + (u32)D_006F4520 * 0x270;
    f32 ox = camAimPos.x - *(f32*)(cam + 0x20);
    f32 oy = camAimPos.y - *(f32*)(cam + 0x24);
    f32 oz = camAimPos.z - *(f32*)(cam + 0x28);

    CMatrix camMat;
    camMat.right.x = *(f32*)D_006F44D0; camMat.right.y = D_006F44D4; camMat.right.z = D_006F44D8; camMat.right.pad = D_006F44DC;
    camMat.up.x = D_006F44E0; camMat.up.y = D_006F44E4; camMat.up.z = D_006F44E8; camMat.up.pad = D_006F44EC;
    camMat.at.x = D_006F44F0; camMat.at.y = D_006F44F4; camMat.at.z = D_006F44F8; camMat.at.pad = D_006F44FC;
    camMat.pos.x = D_006F4500 + ox; camMat.pos.y = D_006F4504 + oy; camMat.pos.z = D_006F4508 + oz; camMat.pos.pad = D_006F450C;

    CMatrix invCamMat;
    invCamMat.right.x = camMat.right.x; invCamMat.right.y = camMat.up.x; invCamMat.right.z = camMat.at.x; invCamMat.right.pad = 0.0f;
    invCamMat.up.x = camMat.right.y; invCamMat.up.y = camMat.up.y; invCamMat.up.z = camMat.at.y; invCamMat.up.pad = 0.0f;
    invCamMat.at.x = camMat.right.z; invCamMat.at.y = camMat.up.z; invCamMat.at.z = camMat.at.z; invCamMat.at.pad = 0.0f;
    invCamMat.pos.x = -(camMat.right.x * camMat.pos.x + camMat.right.y * camMat.pos.y + camMat.right.z * camMat.pos.z);
    invCamMat.pos.y = -(camMat.up.x * camMat.pos.x + camMat.up.y * camMat.pos.y + camMat.up.z * camMat.pos.z);
    invCamMat.pos.z = -(camMat.at.x * camMat.pos.x + camMat.at.y * camMat.pos.y + camMat.at.z * camMat.pos.z);
    invCamMat.pos.pad = 1.0f;

    u8* ent = *(u8**)(p + 0xCF8);
    CVectorPad targetPos = *(CVectorPad*)(ent + 0x30);

    CMatrix* pedMat = (CMatrix*)p;
    CMatrix invPedMat;
    invPedMat.right.x = pedMat->right.x; invPedMat.right.y = pedMat->up.x; invPedMat.right.z = pedMat->at.x; invPedMat.right.pad = 0.0f;
    invPedMat.up.x = pedMat->right.y; invPedMat.up.y = pedMat->up.y; invPedMat.up.z = pedMat->at.y; invPedMat.up.pad = 0.0f;
    invPedMat.at.x = pedMat->right.z; invPedMat.at.y = pedMat->up.z; invPedMat.at.z = pedMat->at.z; invPedMat.at.pad = 0.0f;
    invPedMat.pos.x = -(invPedMat.right.x * pedMat->pos.x + invPedMat.up.x * pedMat->pos.y + invPedMat.at.x * pedMat->pos.z);
    invPedMat.pos.y = -(invPedMat.right.y * pedMat->pos.x + invPedMat.up.y * pedMat->pos.y + invPedMat.at.y * pedMat->pos.z);
    invPedMat.pos.z = -(invPedMat.right.z * pedMat->pos.x + invPedMat.up.z * pedMat->pos.y + invPedMat.at.z * pedMat->pos.z);
    invPedMat.pos.pad = 1.0f;

    f32 lx = invPedMat.right.x * targetPos.x + invPedMat.up.x * targetPos.y + invPedMat.at.x * targetPos.z + invPedMat.pos.x;
    f32 ly = invPedMat.right.y * targetPos.x + invPedMat.up.y * targetPos.y + invPedMat.at.y * targetPos.z + invPedMat.pos.y;
    f32 lz = invPedMat.right.z * targetPos.x + invPedMat.up.z * targetPos.y + invPedMat.at.z * targetPos.z + invPedMat.pos.z;
    f32 l2 = lx * lx + ly * ly + lz * lz;
    if (l2 > 0.0f) {
        f32 inv = 1.0f / sqrtf(l2);
        lx *= inv; ly *= inv; lz *= inv;
    } else {
        lx = 1.0f;
    }
    f32 curPitch = FUN_0044a448(lz) * 57.295776f;

    if (lookY != 0.0f) {
        f32 d = sqrtf((targetPos.x - camAimPos.x) * (targetPos.x - camAimPos.x) +
                      (targetPos.y - camAimPos.y) * (targetPos.y - camAimPos.y) +
                      (targetPos.z - camAimPos.z) * (targetPos.z - camAimPos.z));
        CVectorPad newPos = targetPos;
        newPos.z += lookY * d * 0.00033333333f;
        f32 nlx = invPedMat.right.x * newPos.x + invPedMat.up.x * newPos.y + invPedMat.at.x * newPos.z + invPedMat.pos.x;
        f32 nly = invPedMat.right.y * newPos.x + invPedMat.up.y * newPos.y + invPedMat.at.y * newPos.z + invPedMat.pos.y;
        f32 nlz = invPedMat.right.z * newPos.x + invPedMat.up.z * newPos.y + invPedMat.at.z * newPos.z + invPedMat.pos.z;
        f32 nl2 = nlx * nlx + nly * nly + nlz * nlz;
        if (nl2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(nl2);
            nlx *= inv; nly *= inv; nlz *= inv;
        } else {
            nlx = 1.0f;
        }
        f32 newPitch = FUN_0044a448(nlz) * 57.295776f;
        if ((newPitch >= minPitch || newPitch > curPitch) && (newPitch <= maxPitch || newPitch < curPitch)) {
            targetPos = newPos;
            FUN_00472688(targetPos.x, targetPos.y, targetPos.z, *(void**)(p + 0xCF8));
        }
    }

    if (lookX != 0.0f) {
        f32 cx = invCamMat.right.x * targetPos.x + invCamMat.up.x * targetPos.y + invCamMat.at.x * targetPos.z + invCamMat.pos.x;
        f32 cy = invCamMat.right.y * targetPos.x + invCamMat.up.y * targetPos.y + invCamMat.at.y * targetPos.z + invCamMat.pos.y;
        f32 cz = invCamMat.right.z * targetPos.x + invCamMat.up.z * targetPos.y + invCamMat.at.z * targetPos.z + invCamMat.pos.z;
        f32 cl2 = cx * cx + cy * cy + cz * cz;
        if (cl2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(cl2);
            cx *= inv; cy *= inv; cz *= inv;
        } else {
            cx = 1.0f;
        }
        u8* wInfo = FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
        f32 range = *(f32*)(wInfo + 8);
        f32 rz = range * cz;
        CMatrix rotMat;
        rotMat.SetRotateZ(lookX * 0.0003f);
        f32 rx = rotMat.right.x * (range * cx) + rotMat.up.x * (range * cy) + rotMat.at.x * rz;
        f32 ry = rotMat.right.y * (range * cx) + rotMat.up.y * (range * cy) + rotMat.at.y * rz;
        f32 wx = camMat.right.x * rx + camMat.up.x * ry + camMat.at.x * rz + camMat.pos.x;
        f32 wy = camMat.right.y * rx + camMat.up.y * ry + camMat.at.y * rz + camMat.pos.y;
        f32 wz = camMat.right.z * rx + camMat.up.z * ry + camMat.at.z * rz + camMat.pos.z;
        f32 dx = wx - camAimPos.x;
        f32 dy = wy - camAimPos.y;
        f32 dz = wz - camAimPos.z;
        f32 d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(d2);
            dx *= inv; dy *= inv; dz *= inv;
        } else {
            dx = 1.0f;
        }
        f32 yawDiff = FUN_003690e0(FUN_003690b0(dx, dy, 0.0f, 0.0f) - FUN_003690b0(pedMat->up.x, pedMat->up.y, 0.0f, 0.0f));
        if (bLockedVeh || (yawDiff <= 110.0f && yawDiff >= -110.0f) ||
            (yawDiff > 110.0f && yawDiff < D_00486F8C) || (yawDiff < -110.0f && yawDiff > D_00486F8C)) {
            FUN_00472688(wx, wy, wz, *(void**)(p + 0xCF8));
            D_00486F8C = yawDiff;
        }
    }

    u8 colPoint[0x40];
    void* hitEnt = NULL;
    if (FUN_001908c0(&camAimPos, *(u8**)(p + 0xCF8) + 0x30, colPoint, &hitEnt, 1, 1, 1, 1) != 0) {
        if (hitEnt != ped && hitEnt != *(void**)(p + 0x480)) {
            u8* e = *(u8**)(p + 0xCF8);
            f32 tx = *(f32*)(e + 0x30);
            f32 ty = *(f32*)(e + 0x34);
            f32 tz = *(f32*)(e + 0x38);
            f32 lx2 = invPedMat.right.x * tx + invPedMat.up.x * ty + invPedMat.at.x * tz + invPedMat.pos.x;
            f32 ly2 = invPedMat.right.y * tx + invPedMat.up.y * ty + invPedMat.at.y * tz + invPedMat.pos.y;
            f32 lz2 = invPedMat.right.z * tx + invPedMat.up.z * ty + invPedMat.at.z * tz + invPedMat.pos.z;
            f32 l2b = lx2 * lx2 + ly2 * ly2 + lz2 * lz2;
            if (l2b > 0.0f) {
                f32 inv = 1.0f / sqrtf(l2b);
                lx2 *= inv; ly2 *= inv; lz2 *= inv;
            } else {
                lx2 = 1.0f;
            }
            f32 deg = FUN_0044a448(lz2) * 57.295776f;
            if (deg >= 45.0f && deg <= 124.0f) {
                FUN_00472688(*(f32*)colPoint, *(f32*)(colPoint + 4), *(f32*)(colPoint + 8), *(void**)(p + 0xCF8));
            }
        }
    }

    if (bLockedVeh) {
        u8* veh = *(u8**)(p + 0x480);
        *(CVectorPad*)(p + 0xD00) = *(CVectorPad*)(veh + 0x30);
        typedef void (*Fn)(void*);
        ((Fn)(*(void**)(*(u8**)(p + 0x5C) + 0x84)))(ped);
    } else if ((*(u64*)(p + 0xCC8) & 0x20000000000000ULL) && *(u8**)(p + 0x858) != NULL) {
        u8* target = *(u8**)(p + 0x858);
        *(CVectorPad*)(p + 0xD00) = *(CVectorPad*)(target + 0x30);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002343e0);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_00235760(void* ped, s32 weaponType, s64 bIgnoreCur) {
    u8* p = (u8*)ped;
    FUN_00230328();
    u8* wInfo = FUN_00407120(weaponType);
    s32 slot = *(s32*)(wInfo + 0x68);
    s32 slotWep = *(s32*)(p + slot * 0x1C + 0x578);
    if (slotWep == weaponType) return 1;
    if (slotWep != 0 && bIgnoreCur == 0 && (*(s32*)(p + 0x8C4) == 0x10 || *(s32*)(p + 0x8C4) == 0x16)) {
        if ((s64)slot != (s64)*(s8*)(p + 0x789)) return 1;
    }
    return slotWep == 0 ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00235760);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_002357f8(void* ped, void* pad) {
    u8* p = (u8*)ped;
    bool bAddTask = true;
    typedef u8* (*GetIntelFn)(void*);
    typedef u64 (*GetTypeFn)(void*);
    typedef void (*SetPartnerFn)(void*, void*, void*, s32);
    u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
    u64 origType = ((GetTypeFn)(*(void**)(*(u8**)(intel + 0x28) + 8)))(intel);
    if (*(void**)(p + 0x820) == NULL) {
        if (!((*(u32*)(intel + 8) >> 9) & 1)) {
            s32 pt = (s32)((GetTypeFn)(*(void**)(*(u8**)(intel + 0x28) + 8)))(intel);
            if (!((*(u64*)(*(u8**)(D_00481960 + 8) + pt * 0x40 + 0x28) >> 0x22) & 1)) {
                if (*(void**)(intel + 0xC) != NULL) {
                    u64 curType = ((GetTypeFn)(*(void**)(*(u8**)(intel + 0x28) + 8)))(intel);
                    if (curType != D_00481960[0x1C]) {
                        u64 curType2 = ((GetTypeFn)(*(void**)(*(u8**)(intel + 0x28) + 8)))(intel);
                        if (curType2 == D_00481960[0x1D]) {
                            ((SetPartnerFn)(*(void**)(*(u8**)(intel + 0x28) + 0x18)))(intel, ped, NULL, 1);
                        } else {
                            ((SetPartnerFn)(*(void**)(*(u8**)(intel + 0x28) + 0x18)))(intel, ped, NULL, 0);
                        }
                        goto after_target;
                    }
                }
                if (*(s32*)(p + 0x8C4) == 0x11) {
                    ((SetPartnerFn)(*(void**)(*(u8**)(intel + 0x28) + 0x18)))(intel, ped, NULL, 1);
                    FUN_00201ef0(ped);
                } else {
                    u8* partner = *(u8**)(intel + 0xC);
                    if (partner != NULL && (*(u64*)(partner + 0x48) & 0xE) == 6) {
                        bAddTask = (*(s32*)(partner + 0x8C4) != 0x3A);
                    }
                }
            } else {
                bAddTask = false;
            }
        } else {
            bAddTask = false;
        }
    } else {
        if (*(s32*)(p + 0x8C4) == 0x11 &&
            FUN_002ceb08(p + *(s8*)(p + 0x789) * 0x1C + 0x574) != 0 &&
            *(void**)(intel + 0xC) == *(void**)(p + 0x820) &&
            (*(u64*)(*(u8**)(intel + 0xC) + 0x48) & 0xE) == 6) {
            s32 pt = (s32)((GetTypeFn)(*(void**)(*(u8**)(intel + 0x28) + 8)))(intel);
            if (!((*(u64*)(*(u8**)(D_00481960 + 8) + pt * 0x40 + 0x28) >> 0x22) & 1) &&
                FUN_001d25c0(ped, *(void**)(p + 0x820)) == 0) {
                bAddTask = false;
                ((SetPartnerFn)(*(void**)(*(u8**)(intel + 0x28) + 0x18)))(intel, ped, NULL, 1);
                FUN_00219340(ped, 0x16);
            }
        }
        if (bAddTask) {
            ((SetPartnerFn)(*(void**)(*(u8**)(intel + 0x28) + 0x18)))(intel, ped, *(void**)(p + 0x820), 0);
            if (*(void**)(intel + 0xC) != NULL &&
                FUN_001243d0(D_00481960, p + *(s8*)(p + 0x789) * 0x1C + 0x574) != 0) {
                FUN_00219340(ped, 0x11);
            }
        }
    }
after_target:
    u32 taskOut[5];
    for (s32 i = 0; i < 5; i++) taskOut[i] = 0;
    if (D_0048A630 == 0) {
        u8* mgr = *(u8**)(p + 0xCEC) + 4;
        if (bAddTask) {
            FUN_00121df0(mgr, ped, *(void**)(p + 0x820), 0);
        }
        FUN_0032a288(mgr, ped, pad, taskOut);
        FUN_00124c20(mgr, ped, taskOut);
        FUN_0032bc90(mgr, taskOut, ped, 0);
        FUN_00123b78(mgr, ped, taskOut);
    } else {
        u8* mgr = p + 0x7E0;
        FUN_003cd5c0(mgr, ped, taskOut);
        if (FUN_00124c20(mgr, ped, taskOut) != 0) {
            p[0x80C] = 0xFF;
        }
        FUN_003cd208(mgr, taskOut, ped);
        FUN_00123b78(mgr, ped, taskOut);
    }
    u64 newType = FUN_00329cb0(*(u8**)(p + 0xCEC) + 4);
    if (newType == D_00481960[0x1C] && origType != D_00481960[0x1C] &&
        FUN_0023ad18(ped) != 0 && FUN_00219d50(ped) == 0 &&
        *(s32*)(p + 0x8C4) != 0x37 && *(void**)(p + 0x480) == NULL) {
        FUN_00201dc0(ped);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002357f8);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_00235c70(void* ped) {
    u8* p = (u8*)ped;
    s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
    s32 mode;
    if (wt == 0x20) {
        mode = 8;
    } else if (wt == 0x1E || wt == 0x1F) {
        mode = 7;
    } else if (wt == 0x26) {
        mode = 0x2E;
    } else if (wt == 0x27) {
        mode = 0x2F;
    } else {
        FUN_0037c488(D_006F44D0, 0x22, 0, 0);
        return 0;
    }
    FUN_0037c488(D_006F44D0, mode, 0, 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00235c70);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00235d30(void* ped, void* pad) {
    u8* p = (u8*)ped;
    s32 targetBtn = FUN_00286500(pad);
    if (p[0xCCC] != 0 && --p[0xCCC] == 0) {
        if (FUN_002864a8(pad) != 0) {
            targetBtn = 1;
        }
    }
    u32 bFirstPerson = (u32)((*(u64*)(p + 0xE8) >> 0x28) & 1);
    u32* wInfo = (u32*)FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    if ((*(u64*)(p + 0xCC8) & 0x1000000000000ULL) &&
        (*(void**)(p + 0x820) == NULL || bFirstPerson != 0) &&
        !(*(u64*)(p + 0xCC8) & 0x20000000000000ULL)) {
        FUN_00376b98(D_006F44D0);
        FUN_00318f20();
        FUN_001d0820(ped);
    }

    if (FUN_00286578(pad) != 0) {
        if (!(*(u64*)(p + 0x1C8) & 0x200000000000ULL) && *(s32*)(p + 0x8D4) != 5) {
            *(u64*)(p + 0x1C8) |= 0x100000000000ULL;
            FUN_0030a150(ped, 60000, 1);
        }
    }
    if (*(u64*)(p + 0x1C8) & 0x200000000000ULL) {
        if (FUN_00286578(pad) != 0 || *(s32*)(p + 0x8D4) == 5 ||
            FUN_00286580(pad) != 0 || FUN_00286050(pad) != 0 || FUN_00286100(pad) != 0) {
            FUN_0030a468(ped, 1);
            *(u64*)(p + 0x1C8) &= ~0x100000000000ULL;
        }
    }

    FUN_002357f8(ped, pad);
    if (bFirstPerson != 0) {
        *(u64*)(p + 0xCC8) &= ~0x8000000000000ULL;
        *(u64*)(p + 0x1D8) = (*(u64*)(p + 0x1D8) & ~2ULL) | 4ULL;
        FUN_0023a320(ped, 0);
        return;
    }

    if ((*(u64*)(p + 0xCC8) >> 0x33) & 1) {
        if (FUN_002864a8(pad) == 0 && !(*(u64*)(p + 0xCC8) & 0x20000000000000ULL)) {
            bool bVehLock = ((*(u64*)(p + 0xCC8) & 0x8000000000000ULL) != 0 &&
                             *(void**)(p + 0x480) != NULL && FUN_00219d50(ped) != 0);
            if (!bVehLock) {
                *(u64*)(p + 0xCC8) &= ~0x8000000000000ULL;
                *(u64*)(p + 0x1D8) = (*(u64*)(p + 0x1D8) & ~2ULL) | 4ULL;
                FUN_0023a320(ped, 0);
                return;
            }
        }
    }

    if (*wInfo & 0x40) {
        f32 f = (f32)D_00486F7C * 1.25f;
        if (f > 100.0f) f = 100.0f;
        p[0x78E] = (u8)(s32)f;
    } else {
        p[0x78E] = 100;
    }

    FUN_002864a8(pad);
    if (D_00488EB4 != 0) {
        D_00488EB4 = 0;
    }
    if (*(void**)(p + 0x6B0) == NULL) {
        s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
        if (wt == 0x20 || wt == 0x1E || wt == 0x1F || wt == 0x26 || wt == 0x27) {
            if ((FUN_00286500(pad) != 0 && *(s16*)((u8*)pad + 0xA) == 0) || D_006F4CA8 != 0) {
                FUN_00235c70(ped);
                *(f32*)(p + 0xC64) = 0.0f;
                FUN_00215868(1000.0f, ped, *(void**)(p + 0x50), *(s32*)(p + 0x308), 6);
                FUN_00219340(ped, 0xC);
                return;
            }
            if (FUN_0037c568(D_006F44D0) == 0) {
                if (wt == 0x20 || wt == 0x1E || wt == 0x1F || wt == 0x26) {
                    return;
                }
            }
        }
    }

    s32 st = *(s32*)(p + 0x8C4);
    if (st == 0x33 || st == 0x32) {
        s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
        if (wt != 0x18 && wt != 0x19) return;
    }

    if (FUN_00286148(pad) == 0 || ((*(u64*)(p + 0xE8) >> 0x28) & 1) || *(s32*)(p + 0x8D4) == 5 ||
        (*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) == 0x27 && D_006F4CC0 == 0x2F)) {
        *(u32*)(p + 0x35C) &= ~2;
        if (*(s32*)(p + 0x8C4) == 0x10) {
            *(u64*)(p + 0xCC8) |= 0x20000000000ULL;
            *(u64*)(p + 0x1C8) &= ~4ULL;
            if (*(void**)(p + 0x858) != NULL && FUN_0037c568(D_006F44D0) != 0) {
                FUN_001d0198(ped, 0, 0);
            }
        }
    } else {
        if ((*(u64*)(p + 0xCC8) >> 0x33) & 1) {
            if (*(s32*)(p + 0x8C4) == 0x32) {
                FUN_00392e68(ped);
            }
            *(u64*)(p + 0x1C8) |= 4ULL;
        }
        if (p[0xCC8] == (u8)p[0x789]) {
            if (*(void**)(p + 0x820) != NULL && wInfo[1] != 0) {
                if (*(s32*)(p + 0x8C4) == 0x10) {
                    *(f32*)(p + 0xC70) *= FUN_0044aa28(D_00486F80, D_004CD110);
                } else {
                    *(f32*)(p + 0xC70) = 0.0f;
                }
                FUN_001d0970(ped, *(void**)(p + 0x820));
            } else {
                if (*(s32*)(p + 0x8C4) == 0x10) {
                    if (FUN_00286180(pad) != 0) {
                        *(u64*)(p + 0xCC8) |= 0x20000000000ULL;
                    } else if (!(*(u64*)(p + 0xCC8) & 0x20000000000ULL)) {
                        *(f32*)(p + 0xC70) += D_004CD300;
                    }
                } else {
                    *(f32*)(p + 0xC70) = 0.0f;
                    *(u64*)(p + 0xCC8) &= ~0x20000000000ULL;
                }
                s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
                if (wt != 0 && wt != 1 && !(*wInfo & 0x10000)) {
                    if ((wInfo[1] != 0 && wt != 0x24 && wt != 0xD) || FUN_00286180(pad) != 0) {
                        FUN_001d0970(ped, NULL);
                    }
                }
            }
        }
    }

    u8* lockOn = *(u8**)(p + 0x820);
    if (lockOn != NULL &&
        *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) == 0xB &&
        (*(u64*)(lockOn + 0x48) & 0xE) == 6 &&
        *(f32*)(lockOn + 0x4E4) <= 0.0f &&
        !(*(u64*)(p + 0xCC8) & 0x20000000000000ULL)) {
        FUN_0023a320(ped, 0);
    }

    bool bAiming = (FUN_002864a8(pad) != 0 || *(s32*)(p + 0x8C4) == 0x32 ||
                    ((*(u64*)(p + 0xCC8) & 0x20000000000000ULL) != 0 && *(void**)(p + 0x858) != NULL));
    if (bAiming && p[0xCC8] == (u8)p[0x789] &&
        !(*(s32*)(p + 0x8D4) == 5 && wInfo[1] != 0) &&
        FUN_0037c568(D_006F44D0) == 0 && (*wInfo & 0x40)) {
        if ((*(u64*)(p + 0xCC8) & 0x20000000000000ULL) && *(void**)(p + 0x858) == NULL) {
            return;
        }
        if (p[0xCCC] != 0) return;

        if (FUN_00286e30(pad) != 0 && !(*(u64*)(p + 0xCC8) & 0x8000000000000ULL) &&
            FUN_001fa830(ped) == 0 && wInfo[1] != 0 &&
            *(s16*)(D_006F4540 + (u32)D_006F4520 * 0x270) != 0xF &&
            !((*(u64*)(p + 0xE8) >> 0x28) & 1)) {
            FUN_002394d8(ped);
            goto after_lockon_logic;
        }

        u8* curTarget = *(u8**)(p + 0x820);
        if (curTarget == NULL && !(D_00489F80 == 0 && *(s32*)(p + 0xD14) != 0)) {
            if (!((*(u64*)(p + 0xE8) >> 0x28) & 1)) {
                s32 found = 0;
                if (D_00488EB4 != 0) {
                    if (FUN_002d7240(ped) != 0) {
                        FUN_002d68c8(ped);
                        if ((u32)*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) < 12) {
                            FUN_00236f80(ped);
                        }
                    }
                } else if ((targetBtn != 0 && *(s16*)((u8*)pad + 0xA) == 0) || D_006F4CA8 != 0) {
                    if (FUN_002d7240(ped) != 0) {
                        found = FUN_002d68c8(ped);
                        if ((u32)*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) < 12) {
                            FUN_00236f80(ped);
                        }
                    }
                    if (found != 0 && (*(u64*)(p + 0x1C8) & 0x400ULL) &&
                        !(*(u64*)(p + 0xCC8) & 0x8000000000000ULL)) {
                        CVectorPad tmpPos;
                        FUN_00318de8(0.8f, &tmpPos, 0xFF, 0, 0, 0xFF, *(void**)(p + 0x820));
                    }
                }
            }
        } else {
            if (curTarget != NULL) {
                if ((*(u64*)(curTarget + 0x48) & 0xE) == 6 &&
                    ((FUN_00219d50(ped) != 0 && (*(void**)(curTarget + 0x480) == NULL || *(s32*)(*(u8**)(curTarget + 0x480) + 0x354) != 6)) ||
                     (D_00489F80 == 0 && (*(s32*)(curTarget + 0x8C4) == 0x39 || *(s32*)(curTarget + 0x8C4) == 0x3A)))) {
                    FUN_0023a320(ped, 1);
                    return;
                }
                CVectorPad tPos = *(CVectorPad*)(curTarget + 0x30);
                if (FUN_0023a768(ped, &tPos, p + *(s8*)(p + 0x789) * 0x1C + 0x574) != 0) {
                    FUN_0023a320(ped, 0);
                    return;
                }
            }
            typedef u8* (*GetIntelFn)(void*);
            typedef s32 (*GetTypeFn)(void*);
            u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
            s32 pt = ((GetTypeFn)(*(void**)(*(u8**)(intel + 0x28) + 8)))(intel);
            if (!((*(u64*)(*(u8**)(D_00481960 + 8) + pt * 0x40 + 0x28) >> 0xD) & 1)) {
                if (*(void**)(p + 0x820) != NULL) {
                    FUN_0023a420(ped);
                }
                if ((*(void**)(p + 0x820) != NULL || (D_00489F80 == 0 && *(s32*)(p + 0xD14) != 0)) &&
                    !(*(u64*)(p + 0xCC8) & 0x8000000000000ULL)) {
                    if (FUN_00286808(pad) != 0) {
                        FUN_002d6dc0(ped, 1);
                        if ((u32)*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) < 12) {
                            FUN_00236f80(ped);
                        }
                    }
                    if (FUN_00286850(pad) != 0) {
                        FUN_002d6dc0(ped, 0);
                        if ((u32)*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) < 12) {
                            FUN_00236f80(ped);
                        }
                    }
                }
            }
            if (D_00488EB4 == 0) {
                FUN_0037c488(D_006F44D0, 0xB, 0, 0);
                if (*(void**)(p + 0x820) != NULL &&
                    *(s16*)(D_006F4540 + (u32)D_006F4520 * 0x270) != 0xF) {
                    u8* i2 = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
                    s32 pt2 = ((GetTypeFn)(*(void**)(*(u8**)(i2 + 0x28) + 8)))(i2);
                    if (!((*(u64*)(*(u8**)(D_00481960 + 8) + pt2 * 0x40 + 0x28) >> 0xD) & 1)) {
                        FUN_00381478(D_006F44D0, *(u8**)(p + 0x820) + 0x30);
                    }
                }
            }
        }
    } else {
        if (*(void**)(p + 0x820) != NULL || (D_00489F80 == 0 && *(s32*)(p + 0xD14) != 0)) {
            if (!((*(u64*)(p + 0xCC8) >> 0x33) & 1)) {
                FUN_0023a320(ped, 0);
                p[0xCCC] = 6;
            }
        }
    }

after_lockon_logic:
    u8* tgt = *(u8**)(p + 0x820);
    if (tgt != NULL) {
        CVectorPad targetPos;
        targetPos.x = 0.0f; targetPos.y = 0.0f; targetPos.z = 0.0f;
        CVectorPad targetVel;
        targetVel.x = 0.0f; targetVel.y = 0.0f; targetVel.z = 0.0f;
        u64 typeBits = *(u64*)(tgt + 0x48) & 0xE;
        if (typeBits == 6) {
            FUN_002edcd8(tgt + 0x330, &targetPos, 1);
            targetVel = *(CVectorPad*)(*(u8**)(p + 0x820) + 0x140);
        } else if (typeBits == 0xE) {
            targetPos = *(CVectorPad*)(tgt + 0x30);
            typedef s32 (*HasCompFn)(void*, void*);
            u8* veh = *(u8**)(tgt + 0x160);
            if (((HasCompFn)(*(void**)(*(u8**)(veh + 0x84) + 0xC)))(veh, D_00474108) != 0) {
                if (*(void**)(veh + 0x78) == NULL) {
                    u8 outIdx[4];
                    f32 dummy = *(f32*)(veh + 10);
                    *(void**)(veh + 0x78) = FUN_0038e9f8(veh, &dummy, outIdx);
                    veh[4] = outIdx[0];
                }
                u8* comp = *(u8**)(veh + 0x78);
                targetVel = *(CVectorPad*)(comp + 0x60);
            } else {
                u8* comp = *(u8**)(veh + 0x78);
                if (comp == NULL) {
                    u8 outIdx[4];
                    f32 dummy = *(f32*)(veh + 10);
                    comp = (u8*)FUN_0038e9f8(veh, &dummy, outIdx);
                    *(u8**)(veh + 0x78) = comp;
                    veh[4] = outIdx[0];
                }
                targetVel = *(CVectorPad*)(comp + 0x60);
            }
        } else {
            targetPos = *(CVectorPad*)(tgt + 0x30);
        }
        *(CVectorPad*)(p + 0xC90) = targetPos;
        if (!(*(u64*)(p + 0xCC8) & 0x8000000000000ULL)) {
            CVectorPad drawPos = targetPos;
            FUN_00318de8(0.8f, &drawPos, 0xFF, 0, 0, 0xE1, *(void**)(p + 0x820));
        }

        u8* tgt2 = *(u8**)(p + 0x820);
        if ((*(u64*)(tgt2 + 0x48) & 0xE) == 0xE) {
            u8* veh = *(u8**)(tgt2 + 0x160);
            if (veh == NULL || (*(s32*)(p + 0x8C4) != 0x2B && *(s32*)(p + 0x8C4) != 0x2C)) {
                u8* comp = *(u8**)(veh + 0x78);
                if (comp == NULL) {
                    u8 outIdx[4];
                    f32 dummy = *(f32*)(veh + 10);
                    comp = (u8*)FUN_0038e9f8(veh, &dummy, outIdx);
                    *(u8**)(veh + 0x78) = comp;
                    veh[4] = outIdx[0];
                }
                if (comp[0xB4] == '0') {
                    FUN_0023a320(ped, 0);
                }
            } else {
                FUN_0023a320(ped, 0);
            }
        }
        if (!((u8)*wInfo >> 7) || (wInfo[1] == 0 && (*(s32*)(p + 0x8C4) == 0x11 || *(s32*)(p + 0x8C4) == 0x10))) {
            u8* tgt3 = *(u8**)(p + 0x820);
            f32 dx = *(f32*)(tgt3 + 0x30) - *(f32*)(p + 0x30);
            f32 dy = *(f32*)(tgt3 + 0x34) - *(f32*)(p + 0x34);
            typedef u8* (*GetIntelFn)(void*);
            typedef s32 (*GetTypeFn)(void*);
            u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
            s32 pt = ((GetTypeFn)(*(void**)(*(u8**)(intel + 0x28) + 8)))(intel);
            if (!((*(u64*)(*(u8**)(D_00481960 + 8) + pt * 0x40 + 0x28) >> 0xD) & 1) && FUN_0023ad18(ped) != 0) {
                *(f32*)(p + 0x8E4) = (-dx != 0.0f || dy != 0.0f) ? FUN_0044a648(-dx, dy) : 0.0f;
            }
        }
    }
    if (*(void**)(p + 0x820) != NULL) {
        *(u64*)(p + 0xCC8) |= 0x1000000000000ULL;
    } else {
        *(u64*)(p + 0xCC8) &= ~0x1000000000000ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00235d30);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00236f80(void* ped) {
    u8* p = (u8*)ped;
    u8* tgt = *(u8**)(p + 0x820);
    if (tgt != NULL) {
        f32 ang = FUN_0044a648(*(f32*)(p + 0x34) - *(f32*)(tgt + 0x34), *(f32*)(p + 0x30) - *(f32*)(tgt + 0x30));
        if (ang < 0.0f) ang += 6.2831855f;
        ang += 1.5707964f;
        if (ang > 6.2831855f) ang -= 6.2831855f;
        *(f32*)(p + 0x8E4) = ang;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00236f80);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00237048(void* ped, void* pad) {
    u8* p = (u8*)ped;
    if (FUN_002a9e08() != 0 && D_004CD324 != 0xD) {
        goto do_switch;
    }
    if (*(void**)(p + 0x858) != NULL) return;
    if (*(void**)(p + 0x820) == NULL && D_00486F78 == 0 &&
        *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) != 0x24 &&
        *(s32*)(p + 0x8C4) != 0x37) {
        if (FUN_00286458(pad) != 0 && FUN_002a9e08() == 0) {
            if (D_006F4CC0 != 0x22 && D_006F4CC0 != 0x2A && D_006F4CC0 != 7 &&
                D_006F4CC0 != 0x27 && D_006F4CC0 != 8 && D_006F4CC0 != 0x28 && D_006F4CC0 != 0x2F) {
                if (D_006F4CC0 == 0x2E) goto check_ammo;
                s8 s = p[0x789];
                while (true) {
                    s++;
                    p[0xCC8] = s;
                    if (s >= 10) break;
                    if (*(s32*)(p + s * 0x1C + 0x578) != 0 && FUN_002d0320(p + s * 0x1C + 0x574) != 0) {
                        goto check_ammo;
                    }
                }
                p[0xCC8] = 0;
            }
        } else if (FUN_00286408(pad) != 0 && FUN_002a9e08() == 0) {
            if (D_006F4CC0 != 0x22 && D_006F4CC0 != 7 && D_006F4CC0 != 8 &&
                D_006F4CC0 != 0x2F && D_006F4CC0 != 0x2E) {
                s8 s = (s8)p[0x789] - 1;
                p[0xCC8] = s;
                s8 cur;
                do {
                    if ((s8)p[0xCC8] < 0) p[0xCC8] = 9;
                    cur = (s8)p[0xCC8];
                    if (cur == 0) break;
                    if (*(s32*)(p + cur * 0x1C + 0x578) != 0 && FUN_002d0320(p + cur * 0x1C + 0x574) != 0) {
                        goto check_ammo;
                    }
                    cur--;
                    p[0xCC8] = cur;
                } while (cur != 0);
            }
        }
    }

check_ammo:
    {
        u8* wInfo = FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
        if (*(s32*)(wInfo + 4) == 0) {
            u8* weap = p + *(s8*)(p + 0x789) * 0x1C + 0x574;
            if (*(s32*)(weap + 4) != 0x24 || *(s32*)(weap + 0x10) < 1) {
                goto do_switch;
            }
        } else {
            if ((FUN_00286148(pad) != 0 && *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) == 0x23) ||
                *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x584) > 0) {
                goto do_switch;
            }
        }
        if (D_006F4CC0 == 0x22 || D_006F4CC0 == 7 || D_006F4CC0 == 8) return;
        s8 prevSlot = (s8)p[0x789] - 1;
        if (*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578) == 0x24) {
            u32* pool = D_00487A98;
            void* player = FUN_0024a430();
            bool bFoundProj = false;
            for (s32 idx = (s32)pool[2] - 1; idx != -1; idx--) {
                if (idx >= 0 && idx < (s32)pool[2] && !(((u8*)pool[1])[idx] & 0x80)) {
                    u8* obj = (u8*)pool[0] + idx * 0x8C0;
                    if (*(s32*)(obj + 0x354) == 0 && *(void**)(obj + 0x710) == player) {
                        bFoundProj = true;
                        u8* weap = p + *(s8*)(p + 0x789) * 0x1C + 0x574;
                        s32 ammo = *(s32*)(weap + 0x10) + 1;
                        if (ammo > 0) ammo = 1;
                        *(s32*)(weap + 0x10) = ammo;
                        if (*(void**)(obj + 0x294) == player && *(s16*)(obj + 0x2B0) == 0 &&
                            (*(u64*)(obj + 0x260) & 0x4000000000000000ULL) &&
                            (((*(u64*)(obj + 0x48) << 0x1C) >> 0x20) & 0x1F) == 5) {
                            *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x584) = 0;
                            p[0xCC8] = 2;
                            *(void**)(obj + 0x710) = NULL;
                            *(void**)(obj + 0x294) = NULL;
                            *(u64*)(obj + 0x708) &= 0xFFFFF8FFFFFFFFFFULL;
                        }
                    }
                }
            }
            if (!bFoundProj && *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x584) < 1) {
                p[0xCC8] = 2;
            }
        } else {
            p[0xCC8] = prevSlot;
        }
        if ((s8)p[0xCC8] < 0) {
            p[0xCC8] = 0;
        } else if (p[0xCC8] != 6 || *(s32*)(p + 0x620) != 6) {
            while (true) {
                s32 slot = (s8)p[0xCC8];
                if (*(s32*)(p + slot * 0x1C + 0x584) > 0 && slot != 0x11 && slot != 0x10 && slot != 0xC) {
                    break;
                }
                s8 next = (s8)p[0xCC8] - 1;
                p[0xCC8] = next;
                if (next < 0) {
                    p[0xCC8] = 0;
                    break;
                }
                if (next == 6 && *(s32*)(p + 0x620) == 6) break;
            }
        }
    }

do_switch:
    if (*(void**)(p + 0x858) == NULL && p[0xCC8] != p[0x789] &&
        *(s32*)(p + 0x8C4) != 0x10 && *(s32*)(p + 0x8C4) != 0x16 &&
        *(s32*)(p + 0x8C4) != 0x11 && D_00481CF8 == 0) {
        FUN_001dd560(-1000.0f, ped);
        FUN_002376a8(ped, p[0xCC8]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237048);
#endif

INCLUDE_ASM("asm/nonmatchings/playerped", func_002375CC);

#ifdef NON_MATCHING
extern "C" void FUN_002375d0(void* ped) {
    u8* p = (u8*)ped;
    s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
    s32 mode;
    switch (wt) {
    case 0x1C: mode = 0x22; break;
    case 0x1E:
    case 0x1F: mode = 7; break;
    case 0x20: mode = 8; break;
    case 0x25: mode = 0x2D; break;
    case 0x26: mode = 0x2E; break;
    case 0x27: mode = 0x2F; break;
    default:
        if (!(*(u64*)(p + 0xCC8) & 0x20000000000000ULL)) {
            FUN_00376b98(D_006F44D0);
        }
        return;
    }
    FUN_0037c488(D_006F44D0, mode, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002375d0);
#endif

extern "C" void FUN_002376a8(void* ped, s32 slot) {
    u8* p = (u8*)ped;
    if (slot != -1) {
        FUN_002376e0(ped, *(s32*)(p + slot * 0x1C + 0x578));
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_002376e0(void* ped, s32 weaponType) {
    u8* p = (u8*)ped;
    if (*(s32*)(p + 0x8C4) == 0xC || *(s32*)(p + 0x8C4) == 0xD) {
        FUN_00392f10(ped);
        FUN_00376b98(D_006F44D0);
    }
    FUN_00200238(ped, weaponType);
    p[0xCC8] = p[0x789];
    u8* weap = p + *(s8*)(p + 0x789) * 0x1C + 0x574;
    s32 ammo = *(s32*)(weap + 0x10);
    s32 clip = *(s32*)(FUN_00407120(*(s32*)(weap + 4)) + 0x14);
    if (ammo >= clip) ammo = clip;
    *(s32*)(weap + 0xC) = ammo;
    u32* wInfo = (u32*)FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    if (!(*wInfo & 0x40)) {
        FUN_0023a320(ped, 0);
    }
    s32 animId = FUN_00476098(FUN_00407120(0x1E), 0x200000) ? 0x37 : 0xD6;
    u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), animId);
    if (assoc != NULL) {
        *(u32*)(assoc + 8) |= 9;
    }
    FUN_00376b98(D_006F44D0);
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002376e0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00237818(void* ped) {
    u8* p = (u8*)ped;
    FUN_0044a648(-D_006F44E0, D_006F44E4);
    void* pad = FUN_002852a8(0);
    s32 x = FUN_00285700(pad);
    s32 y = FUN_00285858(FUN_002852a8(0));
    FUN_0044a648((f32)(-x), -(f32)y);
    u8* weap = p + *(s8*)(p + 0x789) * 0x1C + 0x574;
    s32 wt = *(s32*)(weap + 4);
    if (wt == 0x20) {
        if (*(s32*)(p + 0x308) == 0x1F) return;
        *(s32*)(p + 0x308) = 0x1F;
    } else if (wt == 0x13 || wt == 0x14 || wt == 0x18 || wt == 0x19 || wt == 0x1A ||
               wt == 0x1B || wt == 3 || wt == 10 || wt == 6 || wt == 9) {
        if (*(s32*)(p + 0x308) == 0x20) return;
        *(s32*)(p + 0x308) = 0x20;
    } else if (wt == 0xB || wt == 0x21 || wt == 0x23) {
        if (*(s32*)(p + 0x308) == 0x24) return;
        *(s32*)(p + 0x308) = 0x24;
    } else if (FUN_002cea98(weap) == 0) {
        if (*(s32*)(p + 0x308) == 0x1E) return;
        *(s32*)(p + 0x308) = 0x1E;
    } else {
        if (*(s32*)(p + 0x308) == 0x21) return;
        *(s32*)(p + 0x308) = 0x21;
    }
    FUN_00231a80(ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237818);
#endif

extern "C" void FUN_002379c0(void* ped) {
    FUN_003aab80((u8*)ped + 0x900);
}

extern "C" void FUN_002379e0(void* ped) {
    FUN_003aac80((u8*)ped + 0x900);
}

#ifdef NON_MATCHING
extern "C" void FUN_00237a00(void* ped) {
    u8* p = (u8*)ped;
    u16 cnt = *(u16*)(p + 0x77A);
    for (s32 i = 0; i < (s32)cnt; i++) {
        u8* nearPed = *(u8**)(p + 0x6F8 + i * 4);
        if (FUN_001ef4c0(ped, nearPed, 0) != 0) {
            CVectorPad pos = *(CVectorPad*)(nearPed + 0x30);
            FUN_00318de8(1.0f, &pos, 0x38, 0, 0x10, 0xFF, NULL);
        }
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237a00);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00237ab8(void* ped, void* pad) {
    u8* p = (u8*)ped;
    u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 0x8D);
    if (assoc != NULL && *(f32*)(assoc + 0x28) == 0.0f && *(f32*)(p + 0xC64) > 1.5f && pad != NULL) {
        if ((f32)FUN_00285690(pad) != 0.0f || (f32)FUN_002857e8(pad) != 0.0f) {
            u8* newAssoc = (u8*)FUN_00215928(ped, *(void**)(p + 0x50), 0, 0x8A);
            *(u32*)(newAssoc + 0x10) = *(u32*)(assoc + 0x10);
            *(u32*)(newAssoc + 0x24) = *(u32*)(assoc + 0x24);
            *(u32*)(newAssoc + 8) = *(u32*)(assoc + 8);
            FUN_0018ec48(newAssoc, assoc);
            FUN_0018ece8(newAssoc, (void*)FUN_00212d20, ped);
            *(u32*)(assoc + 8) |= 4;
            *(f32*)(assoc + 0x24) = -1000.0f;
            if (*(s32*)(p + 0x8C4) == 0x2B || *(s32*)(p + 0x8C4) == 0x2C) {
                FUN_00392f10(ped);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237ab8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00237c30(void* ped) {
    u8* p = (u8*)ped;
    FUN_001eeeb8(ped);
    u16 cnt = *(u16*)(p + 0x77A);
    for (s32 i = 0; i < (s32)cnt; i++) {
        u8* nearPed = *(u8**)(p + 0x6F8 + i * 4);
        if (*(s32*)(nearPed + 0x8F4) == 1) {
            s32 st = *(s32*)(nearPed + 0x8C4);
            if (st != 0x37 && st != 0x3A && st != 0x39) {
                if (FUN_003c4318(nearPed, ped) == 0) {
                    typedef void (*Fn)(void*);
                    ((Fn)(*(void**)(*(u8**)(nearPed + 0x5C) + 0x54)))(nearPed);
                } else if (*(s32*)(nearPed + 0x8A4) == 0) {
                    FUN_00205c20(nearPed, ped, 5000);
                    *(u64*)(nearPed + 0x1C8) |= 0x40000000ULL;
                    FUN_00218750(nearPed);
                    FUN_001ef918(nearPed, 2);
                } else {
                    if (st == 0x3B || st == 0x3D) {
                        FUN_003021c0(nearPed);
                    }
                    FUN_003bc778(nearPed);
                }
            }
        }
    }

    CVector refPos;
    if (FUN_00219d50(ped) == 0 || *(void**)(p + 0x480) == NULL) {
        refPos.x = *(f32*)(p + 0x30);
        refPos.y = *(f32*)(p + 0x34);
        refPos.z = *(f32*)(p + 0x38);
    } else {
        u8* veh = *(u8**)(p + 0x480);
        refPos.x = *(f32*)(veh + 0x30);
        refPos.y = *(f32*)(veh + 0x34);
        refPos.z = *(f32*)(veh + 0x38);
    }

    CVectorPad pos = *(CVectorPad*)(p + 0x30);
    s16 foundCount = 0;
    s32 vehs[8];
    FUN_00194858(15.0f, &pos, 1, &foundCount, 6, vehs, 0, 1, 0);
    for (s32 i = 0; i < (s32)foundCount; i++) {
        u8* veh = (u8*)vehs[i];
        u32 modelFlag = (u32)((*(u64*)(veh + 0x48) << 0x1C) >> 0x20) & 0x1F;
        if (veh[0x264] != 2 && modelFlag != 0 && modelFlag != 0xD) {
            f32 dx = *(f32*)(veh + 0x30) - refPos.x;
            f32 dy = *(f32*)(veh + 0x34) - refPos.y;
            f32 dz = *(f32*)(veh + 0x38) - refPos.z;
            if (dx * dx + dy * dy + dz * dz > 25.0f) {
                veh[0x216] = 1;
                *(u32*)(veh + 0x200) = D_004CD104 + 5000;
            } else {
                if (*(f32*)(veh + 0x10) * (-dx) + *(f32*)(veh + 0x14) * (-dy) > 0.0f) {
                    veh[0x216] = 2;
                } else {
                    veh[0x216] = 8;
                }
                *(u32*)(veh + 0x200) = D_004CD104 + 2000;
            }
            FUN_00433378(veh);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237c30);
#endif

extern "C" void* FUN_00237fb0(void* ped) {
    if (*(void**)D_004E4910 != ped) {
        return NULL;
    }
    return D_004E4910;
}

extern "C" void FUN_00237fc8(void* ped) {
    if (*(s32*)((u8*)ped + 0x8C4) == 0xC) {
        FUN_00376b98(D_006F44D0);
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_00237ff8(void* ped, s64 flag) {
    u8* data = *(u8**)((u8*)ped + 0x554);
    if ((s8)data[0x17] < 0x34) {
        data[0x17]++;
    } else if (flag != 0) {
        if ((s8)data[0x17] < 0x37) {
            data[0x17]++;
        } else {
            data[0x17] = 0x2E;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237ff8);
#endif

extern "C" void FUN_00238038(void* ped) {
    u8* p = (u8*)ped;
    if ((*(u64*)(p + 0xCC8) & 0x80000000000ULL) && *(s32*)(p + 0xC88) != 0) {
        *(s32*)(p + 0xC88) = 0;
        D_004CD168 = 1.0f;
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_00238078(void* ped) {
    u8* p = (u8*)ped;
    if (((D_004CD124 + 2) & 0xF) == 0) {
        *(u64*)(p + 0xCC8) &= ~0x40000000000000ULL;
        return;
    }
    if (*(u64*)(p + 0xCC8) & 0x40000000000000ULL) {
        return;
    }
    *(u64*)(p + 0xCC8) |= 0x40000000000000ULL;
    CVector tmp;
    FUN_002bf1a8(&tmp);
    void* nodes[32];
    s32 count = 0;
    for (s32 i = 0; i < 6; i++) {
        u8* entry = *(u8**)(p + 0xCEC) + i * 0x20;
        u8* cop = *(u8**)(entry + 0x17E0);
        if (cop == NULL || *(s32*)(cop + 0x8C4) == 0x3A || *(void**)(cop + 0x8A0) != ped) {
            *(s32*)(entry + 0x17D0) = 0;
            *(s32*)(entry + 0x17D4) = 0;
            *(s32*)(entry + 0x17D8) = 0;
            *(s32*)(entry + 0x17E0) = 0;
            *(u64*)(entry + 0x17E0) &= ~0x100000000ULL;
        }
    }

    CVectorPad pos = *(CVectorPad*)(p + 0x30);
    s16 vehCount = 0;
    s32 vehs[8];
    FUN_00194858(18.0f, &pos, 1, &vehCount, 6, vehs, 1, 0, 0);
    for (s32 i = 0; i < (s32)vehCount; i++) {
        f32* veh = (f32*)vehs[i];
        u16 mid = *(u16*)((u8*)veh + 0x56);
        u16* models = (u16*)D_0048A040;
        bool bIsPoliceModel = (mid == models[0x16/2] || mid == models[0x18/2] || mid == models[0x1A/2] ||
                               mid == models[0x1C/2] || mid == models[0xD2/2] || mid == models[0xD4/2] ||
                               mid == models[0xD6/2] || mid == models[0xD8/2] || mid == models[0xDA/2] ||
                               mid == models[0xDC/2] || mid == models[0xDE/2] || mid == models[0xE0/2]);
        if (((*(u64*)(veh + 0x12) & 0xE) == 8 && *((u8*)veh + 0x1DA) != 4) || bIsPoliceModel) {
            f32 sideOff = 0.0f, fwdOff = 0.0f;
            if (mid == models[2/2] || mid == models[0xEA/2]) {
                sideOff = 2.957f; fwdOff = 0.147f;
            } else if (mid == models[0xA/2] || mid == models[0x10/2] || mid == models[0xD0/2]) {
                sideOff = 0.744f;
            } else if (mid == models[0xC/2]) {
                sideOff = 0.043f;
            } else if (mid == models[0xE/2]) {
                sideOff = 1.143f; fwdOff = 0.145f;
            } else if (mid == models[0xE6/2] || mid == models[0xEC/2] || bIsPoliceModel) {
                sideOff = 0.0f;
            } else {
                continue;
            }
            f32 wx = veh[0xC] + fwdOff * veh[4] + sideOff * veh[0];
            f32 wy = veh[0xD] + fwdOff * veh[5] + sideOff * veh[1];
            f32 wz = veh[0xE];
            f32 dx = *(f32*)(p + 0x30) - wx;
            f32 dy = *(f32*)(p + 0x34) - wy;
            f32 dz = *(f32*)(p + 0x38) - wz;
            f32 d2 = dx * dx + dy * dy + dz * dz;
            if (d2 > 0.0f) {
                f32 inv = 1.0f / sqrtf(d2);
                dx *= inv; dy *= inv; dz *= inv;
            } else {
                dx = 1.0f;
            }
            CVectorPad pt;
            pt.x = wx - (dx + dx);
            pt.y = wy - (dy + dy);
            pt.z = wz - (dz + dz);
            FUN_00406ef8(&pt, 0);
            if (FUN_00406e18(-1.0f, &pt, -1, 0) != 0) {
                u8* entry = *(u8**)(p + 0xCEC) + count * 0x20;
                *(u64*)(entry + 0x17E0) |= 0x100000000ULL;
                *(CVectorPad*)(entry + 0x17D0) = pt;
                count++;
            }
        }
    }

    s32 tries = 0;
    s32 n1 = FUN_00268e98(25.0f, D_00487490, p + 0x30, 1, 0x1E, nodes, 1, 0, 0) - 1;
    for (s32 idx = n1; count < 6 && idx >= 0; ) {
        s16* node = (s16*)nodes[idx];
        CVectorPad pt;
        pt.x = (f32)node[0] * 0.125f;
        pt.y = (f32)node[1] * 0.125f;
        pt.z = (f32)(s8)node[2];
        if ((s8)node[2] < 0) pt.z -= 100.0f;
        pt.x += -1.0f + 2.0f * FUN_004080b8();
        pt.y += -1.0f + 2.0f * FUN_004080b8();
        f32 dx = pt.x - *(f32*)(p + 0x30);
        f32 dy = pt.y - *(f32*)(p + 0x34);
        if (sqrtf(dx * dx + dy * dy) > 3.5f) {
            FUN_00406ef8(&pt, 0);
            tries++;
            if (FUN_00406e18(-1.0f, &pt, -1, 0) != 0) {
                u8* entry = *(u8**)(p + 0xCEC) + count * 0x20;
                *(CVectorPad*)(entry + 0x17D0) = pt;
                *(u64*)(entry + 0x17E0) &= ~0x100000000ULL;
                count++;
                tries = 0;
            }
        }
        if (tries > 2 || tries == 0) idx--;
    }

    s32 n2 = FUN_00268e98(30.0f, D_00487490, p + 0x30, 0, 0x1E, nodes, 1, 0, 0) - 1;
    for (s32 idx = n2; count < 6 && idx >= 0; ) {
        s16* node = (s16*)nodes[idx];
        CVectorPad pt;
        pt.x = (f32)node[0] * 0.125f;
        pt.y = (f32)node[1] * 0.125f;
        pt.z = (f32)(s8)node[2];
        if ((s8)node[2] < 0) pt.z -= 100.0f;
        tries++;
        pt.x += -2.0f + 4.0f * FUN_004080b8();
        pt.y += -2.0f + 4.0f * FUN_004080b8();
        f32 dx = pt.x - *(f32*)(p + 0x30);
        f32 dy = pt.y - *(f32*)(p + 0x34);
        if (sqrtf(dx * dx + dy * dy) > 3.5f) {
            FUN_00406ef8(&pt, 0);
            if (FUN_00406e18(-1.0f, &pt, -1, 0) != 0) {
                u8* entry = *(u8**)(p + 0xCEC) + count * 0x20;
                *(CVectorPad*)(entry + 0x17D0) = pt;
                *(u64*)(entry + 0x17E0) &= ~0x100000000ULL;
                count++;
                tries = 0;
            }
        }
        if (tries > 2 || tries == 0) idx--;
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238078);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00238bb0(void* ped) {
    u8* p = (u8*)ped;
    if (((D_004CD124 + ((u32)((*(u64*)(p + 0x48) >> 0x36) & 0xFF)) + 7) & 3) == 0) {
        CVectorPad pt;
        FUN_00238eb8(2.0f, ped, (f32*)&pt, p[0xD10]);
        s16 idx = *(s16*)(p + 0xD10);
        if (FUN_0018fc88(p + 0x30, &pt, 1, 1, 0, 1, 0, 0) == 0) {
            *(void**)(*(u8**)(p + 0xCEC) + idx * 4 + 0x1890) = ped;
        } else {
            CVectorPad pt2 = pt;
            void* cur = *(void**)(*(u8**)(p + 0xCEC) + idx * 4 + 0x1890);
            if (FUN_00197908(0.4f, &pt2, (s32)cur, 1, 1, 0, 1, 0, 0) != NULL) {
                *(void**)(*(u8**)(p + 0xCEC) + idx * 4 + 0x1890) = ped;
            } else {
                void** slot = (void**)(*(u8**)(p + 0xCEC) + idx * 4 + 0x1890);
                if (*slot == ped) *slot = NULL;
            }
        }
        s16 next = *(s16*)(p + 0xD10) + 1;
        *(s16*)(p + 0xD10) = next;
        if (next > 5) *(s16*)(p + 0xD10) = 0;
    }

    for (s32 i = 0; i < 6; i++) {
        void** slot = (void**)(*(u8**)(p + 0xCEC) + i * 4 + 0x1890);
        u8* cop = (u8*)*slot;
        if (cop != NULL && cop != ped) {
            if (*(s32*)(cop + 0x8C4) == 0x3A || *(void**)(cop + 0x8A0) != ped) {
                *slot = NULL;
            } else {
                s32 task = *(s32*)(cop + 0x8A4);
                if (task == 8 || task == 9 || task == 0x32) {
                    CVectorPad pt;
                    FUN_00238eb8(2.0f, ped, (f32*)&pt, (u8)i);
                    f32 dx = pt.x - *(f32*)(p + 0x30);
                    f32 dy = pt.y - *(f32*)(p + 0x34);
                    f32 dz = pt.z - *(f32*)(p + 0x38);
                    if (dx * dx + dy * dy + dz * dz > 12.25f) {
                        *slot = NULL;
                    }
                } else {
                    *slot = NULL;
                }
            }
        }
    }

    u8* extra = *(u8**)(p + 0xCEC);
    if (*(void**)(extra + 0x1890) == ped && *(void**)(extra + 0x1894) == ped &&
        *(void**)(extra + 0x1898) == ped && *(void**)(extra + 0x18A0) == ped &&
        *(void**)(extra + 0x18A4) == ped) {
        *(u64*)(p + 0xCC8) |= 0x200000000000ULL;
    } else {
        *(u64*)(p + 0xCC8) &= ~0x200000000000ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238bb0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00238eb8(f32 dist, void* ped, f32* outPos, u8 idx) {
    u8* p = (u8*)ped;
    outPos[0] = *(f32*)(p + 0x30);
    outPos[1] = *(f32*)(p + 0x34);
    outPos[2] = *(f32*)(p + 0x38);
    outPos[3] = *(f32*)(p + 0x3C);
    switch (idx) {
    case 0:
        outPos[1] += dist;
        break;
    case 1:
        outPos[0] += dist * 0.8660254f;
        outPos[1] += dist * 0.5f;
        break;
    case 2:
        outPos[0] += dist * 0.8660254f;
        outPos[1] -= dist * 0.5f;
        break;
    case 3:
        outPos[1] -= dist;
        break;
    case 4:
        outPos[0] -= dist * 0.8660254f;
        outPos[1] -= dist * 0.5f;
        break;
    case 5:
        outPos[0] -= dist * 0.8660254f;
        outPos[1] += dist * 0.5f;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238eb8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00238ff0(void* ped, void* cop) {
    u8* p = (u8*)ped;
    for (s32 i = 0; i < 6; i++) {
        void** slot = (void**)(*(u8**)(p + 0xCEC) + i * 4 + 0x1890);
        if (*slot == cop) {
            *slot = NULL;
            *(s32*)((u8*)cop + 0x6D0) = 0;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238ff0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00239040(void* ped) {
    u8* p = (u8*)ped;
    if (D_00489F8C != 0) return;
    u16 cnt = *(u16*)(p + 0x77A);
    for (s32 i = 0; i < (s32)cnt; i++) {
        u8* nearPed = *(u8**)(p + 0x6F8 + i * 4);
        if (nearPed == NULL || *(u32*)(nearPed + 0x6DC) >= D_004CD104) continue;
        if (FUN_00255da8() != 0) continue;
        u16 mid = *(u16*)(nearPed + 0x56);
        if (FUN_002b4590(mid) != 0) {
            f32 dx = *(f32*)(nearPed + 0x30) - *(f32*)(p + 0x30);
            f32 dy = *(f32*)(nearPed + 0x34) - *(f32*)(p + 0x34);
            f32 dz = *(f32*)(nearPed + 0x38) - *(f32*)(p + 0x38);
            f32 nx = -dx, ny = -dy, nz = -dz;
            f32 l2 = nx * nx + ny * ny + nz * nz;
            if (l2 > 0.0f) {
                f32 inv = 1.0f / sqrtf(l2);
                nx *= inv; ny *= inv; nz *= inv;
            } else {
                nx = 1.0f;
            }
            if (nx * *(f32*)(nearPed + 0x10) + ny * *(f32*)(nearPed + 0x14) + nz * *(f32*)(nearPed + 0x18) > 0.707f &&
                *(f32*)(nearPed + 0x10) * *(f32*)(p + 0x10) + *(f32*)(nearPed + 0x14) * *(f32*)(p + 0x14) + *(f32*)(nearPed + 0x18) * *(f32*)(p + 0x18) < -0.707f &&
                dx * dx + dy * dy + dz * dz < 9.0f &&
                *(s32*)(nearPed + 0x8A4) == 0) {
                FUN_003bb670(nearPed, 0x33, ped);
                *(u32*)(nearPed + 0x6DC) = D_004CD104 + 10000;
                FUN_00174a90(nearPed, 0x93);
            }
        } else if (FUN_002b4598(mid) != 0 && FUN_00219d50(ped) != 0 && *(void**)(p + 0x480) != NULL &&
                   FUN_003ea040(*(void**)(p + 0x480)) != 0) {
            u8* veh = *(u8**)(p + 0x480);
            if (*(s32*)(veh + 0x354) == 0) {
                f32 dx = *(f32*)(nearPed + 0x30) - *(f32*)(veh + 0x30);
                f32 dy = *(f32*)(nearPed + 0x34) - *(f32*)(veh + 0x34);
                f32 dz = *(f32*)(nearPed + 0x38) - *(f32*)(veh + 0x38);
                typedef s32 (*HasSeatFn)(void*, s32, s32);
                if (dx * dx + dy * dy + dz * dz < 25.0f &&
                    ((HasSeatFn)(*(void**)(*(u8**)(veh + 0x5C) + 0xB4)))(veh, 10, 0) != 0 &&
                    *(s32*)(nearPed + 0x8A4) == 0) {
                    FUN_003bb670(nearPed, 0x1F, veh);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00239040);
#endif

INCLUDE_ASM("asm/nonmatchings/playerped", func_00239398);

extern "C" void* FUN_002393a0(void* ped) {
    return (u8*)ped + 0xD12;
}

#ifdef NON_MATCHING
extern "C" s32 FUN_002393a8(void* ped) {
    if (FUN_00239420(ped) != 0) return 1;
    if (FUN_00239430(ped) != 0) return 1;
    if (FUN_00239440(ped) != 0) return 1;
    if (FUN_002a9e08() != 0) return 1;
    if ((((u8*)ped)[0xD12] >> 4) & 1) return 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002393a8);
#endif

extern "C" u8 FUN_00239420(void* ped) {
    return ((u8*)ped)[0xD12] & 1;
}

extern "C" u8 FUN_00239430(void* ped) {
    return (((u8*)ped)[0xD12] >> 1) & 1;
}

extern "C" u8 FUN_00239440(void* ped) {
    return (((u8*)ped)[0xD12] >> 2) & 1;
}

#ifdef NON_MATCHING
extern "C" void FUN_00239450(void* ped) {
    u8* p = (u8*)ped;
    if ((p[0xD12] >> 4) & 1) {
        u8* veh = *(u8**)(p + 0x480);
        if (veh != NULL) {
            if (*(s32*)(veh + 0x354) == 0) {
                *(f32*)(veh + 0x744) = 1.0f;
            } else {
                *(f32*)(veh + 0x5D4) = 1.0f;
            }
        }
    }
    *(s32*)(p + 0xCF0) = 0;
    p[0xD12] = 0;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00239450);
#endif

extern "C" {
void FUN_002394a8(void) {
}

void FUN_002394b0(void) {
}

void FUN_002394b8(void) {
}

void FUN_002394c0(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/playerped", func_002394C8);

#ifdef NON_MATCHING
extern "C" void FUN_002394d8(void* ped) {
    u8* p = (u8*)ped;
    p[0x788] = 0xFF;
    *(u64*)(p + 0xCC8) |= 0x8000000000000ULL;
    CVectorPad pos;
    FUN_00239888(&pos, ped);
    FUN_00472688(pos.x, pos.y, pos.z, *(void**)(p + 0xCF8));
    u8* ent = *(u8**)(p + 0xCF8);
    CVectorPad camPos;
    FUN_002962d8(&camPos, D_006F4540 + (u32)D_006F4520 * 0x270, ped);
    f32 dx = *(f32*)(ent + 0x30) - camPos.x;
    f32 dy = *(f32*)(ent + 0x34) - camPos.y;
    f32 dz = *(f32*)(ent + 0x38) - camPos.z;
    f32 diff = FUN_003690e0(FUN_003690b0(dx, dy, 0.0f, 0.0f) - FUN_003690b0(*(f32*)(p + 0x10), *(f32*)(p + 0x14), 0.0f, 0.0f));
    if (diff <= -110.0f || diff >= 110.0f) {
        f32 d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(d2);
            dx *= inv; dy *= inv; dz *= inv;
        } else {
            dx = 1.0f;
        }
        f32 ang = FUN_0044a648(-dx, dy);
        *(f32*)(p + 0x8E4) = ang;
        *(f32*)(p + 0x8E0) = ang;
    }
    *(u64*)(p + 0x1C8) |= 0x400ULL;
    CVectorPad drawPos = *(CVectorPad*)(ent + 0x30);
    FUN_00318de8(0.8f, &drawPos, 0xFF, 0xFF, 0xFF, 0xFF, ent);
    typedef void (*Fn)(void*, void*);
    ((Fn)(*(void**)(*(u8**)(p + 0x5C) + 0x7C)))(ped, *(void**)(p + 0xCF8));
    D_00486F78 = 1;
    FUN_001d0198(ped, (s32)*(void**)(p + 0xCF8), 0);
    if ((*(u64*)(p + 0xCC8) & 0x8000000000000ULL) && *(void**)(p + 0x480) != NULL && FUN_00219d50(ped) != 0) {
        u8* veh = *(u8**)(p + 0x480);
        *(CVectorPad*)(p + 0xD00) = *(CVectorPad*)(veh + 0x30);
        FUN_00219418(ped, 0);
        FUN_00178770(*(void**)(p + 0x50), 0);
        if (*(s32*)(veh + 0x354) != 6) {
            void* assoc;
            if (FUN_003f3968(veh, 1) == ped || FUN_003f3968(veh, 3) == ped) {
                *(u64*)(p + 0x1D0) |= 0x8000000000000000ULL;
                assoc = FUN_00215928(ped, *(void**)(p + 0x50), 0x3B, 0xF2);
            } else {
                *(u64*)(p + 0x1D0) &= ~0x8000000000000000ULL;
                assoc = FUN_00215928(ped, *(void**)(p + 0x50), 0x3B, 0xEB);
            }
            FUN_0018ece8(assoc, (void*)FUN_002161f8, ped);
        }
        CVectorPad p2;
        FUN_00239888(&p2, ped);
        FUN_00472688(p2.x, p2.y, p2.z, *(void**)(p + 0xCF8));
        *(u64*)(p + 0x1D8) |= 1ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002394d8);
#endif

#ifdef NON_MATCHING
extern "C" void* FUN_00239888(void* out, void* ped) {
    u8* p = (u8*)ped;
    CVectorPad* res = (CVectorPad*)out;
    u8* wInfo = FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    u8* veh = *(u8**)(p + 0x480);
    if (!((*(u64*)(p + 0xCC8) & 0x8000000000000ULL) && veh != NULL && FUN_00219d50(ped) != 0)) {
        if (*(s32*)(p + 0x8C4) != 0x33) {
            u8* target = *(u8**)(p + 0x820);
            if (target == NULL) {
                CVectorPad bonePos;
                FUN_001d8e20(ped, &bonePos, 6);
                f32 range = *(f32*)(wInfo + 8);
                res->x = bonePos.x + range * *(f32*)(p + 0x10);
                res->y = bonePos.y + range * *(f32*)(p + 0x14);
                res->z = bonePos.z + range * *(f32*)(p + 0x18);
                res->pad = bonePos.pad;
                return out;
            }
            f32 fx = *(f32*)(p + 0x10);
            f32 fy = *(f32*)(p + 0x14);
            f32 fz = *(f32*)(p + 0x18);
            f32 fl2 = fx * fx + fy * fy + fz * fz;
            if (fl2 > 0.0f) {
                f32 inv = 1.0f / sqrtf(fl2);
                fx *= inv; fy *= inv; fz *= inv;
            } else {
                fx = 1.0f;
            }
            f32 tx = *(f32*)(target + 0x30) - *(f32*)(p + 0x30);
            f32 ty = *(f32*)(target + 0x34) - *(f32*)(p + 0x34);
            f32 tz = *(f32*)(target + 0x38) - *(f32*)(p + 0x38);
            f32 tl2 = tx * tx + ty * ty + tz * tz;
            if (tl2 > 0.0f) {
                f32 inv = 1.0f / sqrtf(tl2);
                tx *= inv; ty *= inv; tz *= inv;
            } else {
                tx = 1.0f;
            }
            f32 dot = fx * tx + fy * ty + fz * tz;
            FUN_0044a448(dot);
            CMatrix* pedMat = (CMatrix*)p;
            CMatrix invPedMat;
            invPedMat.right.x = pedMat->right.x; invPedMat.right.y = pedMat->up.x; invPedMat.right.z = pedMat->at.x; invPedMat.right.pad = 0.0f;
            invPedMat.up.x = pedMat->right.y; invPedMat.up.y = pedMat->up.y; invPedMat.up.z = pedMat->at.y; invPedMat.up.pad = 0.0f;
            invPedMat.at.x = pedMat->right.z; invPedMat.at.y = pedMat->up.z; invPedMat.at.z = pedMat->at.z; invPedMat.at.pad = 0.0f;
            invPedMat.pos.x = -(invPedMat.right.x * pedMat->pos.x + invPedMat.up.x * pedMat->pos.y + invPedMat.at.x * pedMat->pos.z);
            invPedMat.pos.y = -(invPedMat.right.y * pedMat->pos.x + invPedMat.up.y * pedMat->pos.y + invPedMat.at.y * pedMat->pos.z);
            invPedMat.pos.z = -(invPedMat.right.z * pedMat->pos.x + invPedMat.up.z * pedMat->pos.y + invPedMat.at.z * pedMat->pos.z);
            invPedMat.pos.pad = 1.0f;

            if (dot >= FUN_0044a0e0(1.9198622f)) {
                f32 lx = invPedMat.right.x * *(f32*)(target + 0x30) + invPedMat.up.x * *(f32*)(target + 0x34) + invPedMat.at.x * *(f32*)(target + 0x38) + invPedMat.pos.x;
                f32 ly = invPedMat.right.y * *(f32*)(target + 0x30) + invPedMat.up.y * *(f32*)(target + 0x34) + invPedMat.at.y * *(f32*)(target + 0x38) + invPedMat.pos.y;
                f32 lz = invPedMat.right.z * *(f32*)(target + 0x30) + invPedMat.up.z * *(f32*)(target + 0x34) + invPedMat.at.z * *(f32*)(target + 0x38) + invPedMat.pos.z;
                f32 ll2 = lx * lx + ly * ly + lz * lz;
                if (ll2 > 0.0f) {
                    f32 inv = 1.0f / sqrtf(ll2);
                    lx *= inv; ly *= inv; lz *= inv;
                } else {
                    lx = 1.0f;
                }
                lx *= 15.0f; ly *= 15.0f; lz *= 15.0f;
                res->x = pedMat->right.x * lx + pedMat->up.x * ly + pedMat->at.x * lz + pedMat->pos.x;
                res->y = pedMat->right.y * lx + pedMat->up.y * ly + pedMat->at.y * lz + pedMat->pos.y;
                res->z = pedMat->right.z * lx + pedMat->up.z * ly + pedMat->at.z * lz + pedMat->pos.z;
            } else {
                f32 lx = invPedMat.right.x * *(f32*)(target + 0x30) + invPedMat.up.x * *(f32*)(target + 0x34) + invPedMat.at.x * *(f32*)(target + 0x38) + invPedMat.pos.x;
                f32 angDeg = (lx < 0.0f) ? 105.0f : -105.0f;
                f32 c = FUN_0044a0e0(angDeg * 0.017453294f);
                f32 s = FUN_0044a2d0(angDeg * 0.017453294f);
                f32 ux = pedMat->up.x * 15.0f;
                f32 uy = pedMat->up.y * 15.0f;
                res->x = c * ux - s * uy + pedMat->pos.x;
                res->y = s * ux + c * uy + pedMat->pos.y;
                res->z = *(f32*)(target + 0x38);
            }
            return out;
        }
    }
    f32 range = *(f32*)(wInfo + 8);
    if (*(u64*)(p + 0xCC8) & 0x10000000000000ULL) {
        res->x = *(f32*)(veh + 0x30) + range * *(f32*)(veh + 0x10);
        res->y = *(f32*)(veh + 0x34) + range * *(f32*)(veh + 0x14);
        res->z = *(f32*)(veh + 0x38) + range * *(f32*)(veh + 0x18);
    } else if (*(s64*)(p + 0x1D0) < 0) {
        res->x = *(f32*)(veh + 0x30) - range * *(f32*)(veh + 0x0);
        res->y = *(f32*)(veh + 0x34) - range * *(f32*)(veh + 0x4);
        res->z = *(f32*)(veh + 0x38) - range * *(f32*)(veh + 0x8);
    } else {
        res->x = *(f32*)(veh + 0x30) + range * *(f32*)(veh + 0x0);
        res->y = *(f32*)(veh + 0x34) + range * *(f32*)(veh + 0x4);
        res->z = *(f32*)(veh + 0x38) + range * *(f32*)(veh + 0x8);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00239888);
#endif

extern "C" void FUN_0023a2c8(void* ped) {
    if (!(*(u64*)((u8*)ped + 0x48) & 0x8000000000000ULL)) {
        FUN_00201300(ped);
    }
}

extern "C" void FUN_0023a300(void* ped) {
    FUN_003aac38((u8*)ped + 0x900);
}

#ifdef NON_MATCHING
extern "C" void FUN_0023a320(void* ped, s64 keepTarget) {
    u8* p = (u8*)ped;
    if (*(s32*)(p + 0x550) == 0) {
        typedef void (*ClearTargetFn)(void*, void*);
        typedef u8* (*GetIntelFn)(void*);
        typedef void (*SetPartnerFn)(void*, void*, void*, s32);
        ((ClearTargetFn)(*(void**)(*(u8**)(p + 0x5C) + 0x7C)))(ped, NULL);
        u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
        if (!((*(u32*)(intel + 8) >> 9) & 1)) {
            u8* i2 = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
            ((SetPartnerFn)(*(void**)(*(u8**)(i2 + 0x28) + 0x18)))(i2, ped, NULL, 0);
        }
        FUN_00376b98(D_006F44D0);
        FUN_00318f20();
    }
    FUN_001d0820(ped);
    *(u64*)(p + 0xCC8) &= ~0x8000000000000ULL;
    if (keepTarget == 0) {
        *(s32*)(p + 0xD14) = 0;
    }
    if (*(u64*)(p + 0x1D8) & 1ULL) {
        *(s32*)(p + 0x6B4) = 0;
        *(u64*)(p + 0x1D8) &= ~1ULL;
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a320);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0023a420(void* ped) {
    u8* p = (u8*)ped;
    s8* wInfo = (s8*)FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    if (*wInfo >= 0 && *(s32*)(p + 0x8C4) != 0x11) {
        typedef u8* (*GetIntelFn)(void*);
        typedef s64 (*GetStateFn)(void*, void*);
        u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
        if (((GetStateFn)(*(void**)(*(u8**)(intel + 0x28) + 0x10)))(intel, ped) == 5) {
            u8* tgt = *(u8**)(p + 0x820);
            f32 ang = FUN_0044a648(*(f32*)(p + 0x30) - *(f32*)(tgt + 0x30), *(f32*)(tgt + 0x34) - *(f32*)(p + 0x34));
            f32 diff = FUN_00369178(*(f32*)(p + 0x8E0) - ang);
            if (diff < -0.43633235f) {
                diff += 0.43633235f;
            } else if (diff > 0.43633235f) {
                diff -= 0.43633235f;
            } else {
                return;
            }
            *(f32*)(p + 0x8E0) -= diff;
            *(f32*)(p + 0x8E4) -= diff;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a420);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_0023a538(void* ped) {
    u8* p = (u8*)ped;
    s8* wInfo = (s8*)FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    if (*wInfo >= 0 && *(void**)(p + 0x820) != NULL) {
        return true;
    }
    return (*(u64*)(p + 0xCC8) & 0x8000000000000ULL) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a538);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_0023a5a8(void* ped, f32* pos, u8* weap, s64 bCheckAngle) {
    u8* p = (u8*)ped;
    if (bCheckAngle != 0) {
        f32 ang = FUN_0044a648(*(f32*)(p + 0x30) - pos[0], pos[1] - *(f32*)(p + 0x34));
        f32 diff = FUN_00369178(ang - *(f32*)(p + 0x8E0));
        if (diff < 0.0f) diff = -diff;
        s8* wInfo = (s8*)FUN_00407120(*(s32*)(weap + 4));
        if (*wInfo >= 0 && diff > 1.5707964f) {
            return 0;
        }
    }
    s8* wInfo = (s8*)FUN_00407120(*(s32*)(weap + 4));
    if (*wInfo < 0) {
        return 1;
    }
    f32 dx = pos[0] - *(f32*)(p + 0x30);
    f32 dy = pos[1] - *(f32*)(p + 0x34);
    f32 dz = pos[2] - *(f32*)(p + 0x38);
    if (dz < 0.0f) dz = -dz;
    return (dz <= sqrtf(dx * dx + dy * dy)) ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a5a8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0023a6d0(void* ped, s32 pedHandle) {
    s32* arr = (s32*)((u8*)ped + 0xC78);
    for (s32 i = 0; i < 4; i++) {
        if (arr[i] == pedHandle) return;
    }
    for (s32 i = 0; i < 4; i++) {
        if (FUN_00471818(D_00487AA4, arr[i]) == 0) {
            arr[i] = pedHandle;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a6d0);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_0023a768(void* ped, void* posPtr, void* weapPtr) {
    u8* p = (u8*)ped;
    f32* pos = (f32*)posPtr;
    u8* weap = (u8*)weapPtr;
    if (*(u64*)(p + 0xCC8) & 0x8000000000000ULL) {
        return 0;
    }
    f32 dx = pos[0] - *(f32*)(p + 0x30);
    f32 dy = pos[1] - *(f32*)(p + 0x34);
    f32 dz = pos[2] - *(f32*)(p + 0x38);
    u8* wInfo = FUN_00407120(*(s32*)(weap + 4));
    return (sqrtf(dx * dx + dy * dy + dz * dz) <= *(f32*)(wInfo + 8)) ? 0 : 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a768);
#endif

INCLUDE_ASM("asm/nonmatchings/playerped", func_0023A810);

INCLUDE_ASM("asm/nonmatchings/playerped", func_0023A838);

extern "C" void* FUN_0023a860(void* ped) {
    return *(u8**)((u8*)ped + 0xCEC) + 0x9C;
}

#ifdef NON_MATCHING
extern "C" s32 FUN_0023a870(f32 amount, void* ped, s64 drain) {
    u8* p = (u8*)ped;
    if (drain == 0) {
        f32 s = *(f32*)(p + 0xCD0) + D_004CD110 * amount * 0.5f;
        if (s > *(f32*)(p + 0xC68)) s = *(f32*)(p + 0xC68);
        *(f32*)(p + 0xCD0) = s;
        return 0;
    }
    if (*(s32*)(D_004E4A78 + (u32)D_004CD128 * 0x190) != 0 ||
        (*(u64*)(p + 0xCC8) & 0x80000000000ULL) || amount == 0.0f) {
        return 1;
    }
    if (*(f32*)(p + 0xCD0) > -100.0f) {
        f32 s = *(f32*)(p + 0xCD0) - D_004CD110 * amount;
        if (s < -100.0f) s = -100.0f;
        *(f32*)(p + 0xCD0) = s;
        return 1;
    }
    return 0;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a870);
#endif

#ifdef NON_MATCHING
extern "C" f32 FUN_0023a948(void* ped, s32 type) {
    u8* p = (u8*)ped;
    void* pad = FUN_00230328();
    bool bCanSprint = false;
    if (!(*(u64*)(p + 0xCC8) & 0x2000000000000ULL)) {
        if (*(f32*)(p + 0x4F8) > 0.0f || *(f32*)(p + 0xCD0) > 0.0f) {
            bCanSprint = true;
        }
    }
    f32* tbl = (f32*)(D_00486F90 + type * 0x20);
    if (FUN_002861f0(pad) != 0 && bCanSprint) {
        f32 s = *(f32*)(p + 0x4F8) + tbl[0];
        if (s > tbl[4]) s = tbl[4];
        *(f32*)(p + 0x4F8) = s;
    } else if (FUN_00286580(pad) != 0 && bCanSprint) {
        f32 s = *(f32*)(p + 0x4F8) - tbl[1] * D_004CD110;
        if (s < 1.0f) s = 1.0f;
        *(f32*)(p + 0x4F8) = s;
    } else if (*(f32*)(p + 0x4F8) > 0.0f) {
        f32 s = *(f32*)(p + 0x4F8) - tbl[2] * D_004CD110;
        if (s < 0.0f) s = 0.0f;
        *(f32*)(p + 0x4F8) = s;
    }

    f32 energy = *(f32*)(p + 0x4F8);
    f32 mult = 0.0f;
    f32 drainRate = 1.0f;
    if (energy > tbl[3]) {
        mult = energy / tbl[3];
        drainRate = tbl[6];
    } else if (energy > 0.0f && bCanSprint) {
        mult = 1.0f;
        drainRate = tbl[5];
    }
    if (mult > 0.0f) {
        if (FUN_0023a870(drainRate, ped, 1) != 0) {
            f32 extra = mult - 1.0f;
            if (extra < 0.0f) extra = 0.0f;
            return tbl[7] * extra + 1.0f;
        }
        *(f32*)(p + 0x4F8) = 0.0f;
    }
    return 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a948);
#endif

#ifdef NON_MATCHING
extern "C" f32 FUN_0023ab80(void* ped, s32 type) {
    f32 energy = *(f32*)((u8*)ped + 0x4F8);
    if (energy <= 5.0f) {
        return (energy > 0.0f) ? 1.0f : 0.0f;
    }
    f32 extra = energy * 0.2f - 1.0f;
    if (extra < 0.0f) extra = 0.0f;
    f32* tbl = (f32*)(D_00486F90 + type * 0x20);
    return tbl[7] * extra + 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ab80);
#endif

extern "C" void* FUN_0023ac08(void* ped) {
    return *(void**)((u8*)ped + 0xCF8);
}

#ifdef NON_MATCHING
extern "C" void FUN_0023ac10(void* ped) {
    u8* p = (u8*)ped;
    s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
    if (wt == 0x18 || wt == 0x19 || wt == 0x1A || wt == 0x1B) {
        u8* tgt = (u8*)FUN_0023ac08(ped);
        if (*(s32*)(*(u8**)(p + 0x480) + 0x354) == 6) {
            FUN_00217188(ped, tgt + 0x30);
        } else {
            FUN_00216b60(ped, tgt + 0x30);
        }
    } else if (*(u64*)(p + 0x1D8) & 1ULL) {
        FUN_00217950(ped);
        FUN_0023a320(ped, 0);
        FUN_001f0e48(ped);
        FUN_00219340(ped, 0x33);
        FUN_002190c0(ped, 0x33);
        FUN_0037bf30(D_006F44D0);
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ac10);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_0023ad18(void* ped) {
    return 0;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ad18);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0023ad28(void* ped, void* ent) {
    u8* p = (u8*)ped;
    FUN_001fa3d8(ped, ent);
    if (D_00489F80 == 0 && ent != NULL) {
        if (*(void**)(p + 0xD14) != NULL) {
            FUN_0036d4f8(*(void**)(p + 0xD14), p + 0xD14);
        }
        *(void**)(p + 0xD14) = ent;
        FUN_0036d480(ent, p + 0xD14);
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ad28);
#endif

extern "C" u8 FUN_0023ada0(void* ped) {
    return (((u8*)ped)[0xD12] >> 5) & 1;
}

extern "C" {
void FUN_0023adb0(void) {
}

void FUN_0023adb8(void) {
}
}

extern "C" void FUN_0023adc0(void* ped) {
    *(u64*)((u8*)ped + 0xCC8) &= ~0x8000000000000ULL;
}

extern "C" void* FUN_0023adf0(void* ped) {
    return *(u8**)((u8*)ped + 0xCEC) + 0xB0;
}

asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", func_0023AE00);

#ifdef NON_MATCHING
extern "C" s32 FUN_0023ae08(void* ped) {
    u32* assoc = (u32*)**(u32***)(*(u8**)((u8*)ped + 0x50) + 0x18);
    while (assoc != NULL) {
        if ((assoc[2] & 0x40000) && !(assoc[2] & 0x10)) {
            return 1;
        }
        assoc = (u32*)assoc[0];
    }
    return 0;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ae08);
#endif
