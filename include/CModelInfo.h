#ifndef CMODELINFO_H
#define CMODELINFO_H

#include "common.h"
#include "CVector.h"
#include "C2dEffect.h"

struct CColModel;

enum ModelInfoType {
    MITYPE_NA = 0,
    MITYPE_SIMPLE,
    MITYPE_MLO,
    MITYPE_TIME,
    MITYPE_WEAPON,
    MITYPE_CLUMP,
    MITYPE_VEHICLE,
    MITYPE_PED,
    MITYPE_XTRACOMPS,
    MITYPE_HAND,
};

struct CBaseModelInfo {
    u8 pad00[0x08];
    u32 m_hashKey;   // 0x08
    union {
        u8 pad0C[0x04];
        void* m_pName; // 0x0C (model name/chunk pointer)
    };
    u8 m_type;       // 0x10
    u8 m_num2dEffects; // 0x11
    u8 m_bOwnsColModel; // 0x12
    u8 pad13;        // 0x13
    void* m_pColModel; // 0x14
    s16 m_2dEffectsID; // 0x18
    u8 pad1A[0x02];
    s16 m_refCount;  // 0x1C
    s16 m_txdSlot;   // 0x1E
    u8 pad20[0x04];
    void** vtable;   // 0x24

    inline CColModel* GetColModel() { return (CColModel*)m_pColModel; }
    inline u8 GetNum2dEffects() const { return m_num2dEffects; }
    inline C2dEffect* Get2dEffect(s32 index) const;
    inline s16 GetTxdSlot() const { return m_txdSlot; }
    inline s16 GetNumRefs() const { return m_refCount; }
    inline void DeleteRwObject() {
        typedef void (*DeleteRwObjectFn)(CBaseModelInfo*);
        ((DeleteRwObjectFn)vtable[0x10 / 4])(this);
    }
    inline void* GetRwObject() {
        typedef void* (*GetRwObjectFn)(CBaseModelInfo*);
        return ((GetRwObjectFn)vtable[0x1C / 4])(this);
    }
    inline s32 GetAnimFileIndex() {
        typedef s32 (*GetAnimFileIndexFn)(CBaseModelInfo*);
        return ((GetAnimFileIndexFn)vtable[0x28 / 4])(this);
    }
    inline void* CreateInstance() {
        typedef void* (*CreateInstanceFn)(CBaseModelInfo*);
        return ((CreateInstanceFn)vtable[0x14 / 4])(this);
    }
    inline void LoadModel(void* model, const void* chunk) {
        typedef void (*LoadModelFn)(CBaseModelInfo*, void*, const void*);
        ((LoadModelFn)vtable[0x2C / 4])(this, model, chunk);
    }
    void AddRef() __asm__("FUN_001ceb00");
    void RemoveRef() __asm__("FUN_001ceb28");
};

struct CSimpleModelInfo : CBaseModelInfo {
    void* m_atomics;         // 0x28 (RpAtomic**)
    f32 m_lodDistances[3];   // 0x2C..0x37
    u8 m_numAtomics;         // 0x38
    u8 m_alpha;              // 0x39
    u16 m_flags;             // 0x3A (bit 10: m_noZwrite)
    CSimpleModelInfo* m_relatedModel; // 0x3C

    inline bool IsNoZwrite() const { return (m_flags & 0x400) != 0; }
    inline bool IsGlass() const { return (m_flags & 0x6000) != 0; }
};

struct CWeaponModelInfo : CSimpleModelInfo {
    union {
        s32 m_animFileIndex;    // 0x40
        char* m_animFileName;   // 0x40
    };
};

struct CVehicleModelInfo {
    CBaseModelInfo base;        // 0x00..0x27
    u8 pad28[0x10];             // 0x28..0x37
    void* m_pHandlingData;      // 0x38
    void* m_pBikeHandling;      // 0x3C
    void* m_pFlyingHandlingData; // 0x40
    void* m_pHandling168;       // 0x44
    void* m_pBoatHandlingData;  // 0x48
    void* m_pBikeHandlingData;  // 0x4C
    u8 pad50[0x04];             // 0x50..0x53
    s32 m_vehicleType;          // 0x54
    f32 m_wheelScale;           // 0x58
    f32 m_wheelScaleRear;       // 0x5C
    CVectorPad m_positions[7];  // 0x60..0xCF (0: headlights, 1: taillights, 6: exhaust)
    u8 padD0[0x84];             // 0xD0..0x153
    f32 m_bikeSteerAngle;       // 0x154
    char m_gameName[0x09];      // 0x158..0x160
    u8 m_numColours;            // 0x161
    u8 m_numScriptColours;      // 0x162
    u8 pad163[0x270 - 0x163];   // 0x163..0x26F
    s16 m_planeLodId;           // 0x270..0x271
    s16 m_frequency;            // 0x272..0x273
    s8 m_level;                 // 0x274
    s8 m_vehicleClass;          // 0x275
    u8 m_nLevelFlags;           // 0x276 (bitmask of levels where this vehicle can spawn)
    u8 pad277[0x27C - 0x277];   // 0x277..0x27B
    u32 m_nVehicleFlags;        // 0x27C
    u8 pad280[0x04];            // 0x280..0x283
    u32 m_nAccelerationSampleIndex; // 0x284..0x287
    u8 m_nBank;                 // 0x288
    u8 m_pad289[3];             // 0x289..0x28B
    u32 m_nHornSample;          // 0x28C..0x28F
    u32 m_nHornFrequency;       // 0x290..0x293
    u32 m_nSirenOrAlarmSample;  // 0x294..0x297
    u32 m_nSirenOrAlarmFrequency; // 0x298..0x29B
    u8 m_pad29C;                // 0x29C
    s8 m_nDefaultRadioStation;  // 0x29D (-1 = choose randomly)

    void SetVehicleColour(u8* col1, u8* col2) __asm__("FUN_00395190");
    void GetWheelPosn(s32 wheel, CVectorPad& outPos, s32 flag = 0) __asm__("FUN_00394ba0");

    inline const CVectorPad& GetFrontSeatPosn() const {
        if (m_vehicleType == 1 || m_vehicleType == 2) {
            return m_positions[0];
        }
        return m_positions[4];
    }
};

struct CPedModelInfo : CBaseModelInfo {
    u8 pad28[0x08];          // 0x28..0x2F (CClumpModelInfo fields)
    s32 m_animGroup;         // 0x30
    s32 m_pedType;           // 0x34
    s32 m_pedStatType;       // 0x38
    s32 m_carsCanDrive;      // 0x3C
    CColModel* m_hitColModel; // 0x40
    s8 radio1;                // 0x44
    s8 radio2;                // 0x45
};

struct CXtraCompsModelInfo {
    u8 pad00[0x24];
    void* m_vtable;      // 0x24
    u8 pad28[0x04];
    s32 field_2C;        // 0x2C
    s32 field_30;        // 0x30
};

class CModelInfo {
public:
    static CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
    static s32 ms_numModelInfos __asm__("D_004CD10C");

    static CBaseModelInfo* GetModelInfo(const char* name, s32* id) __asm__("FUN_001a7c50");
    static CBaseModelInfo* GetModelInfoFromHashKey(u32 hashKey, s32* id) __asm__("FUN_001a7ce8");
    static inline CBaseModelInfo* GetModelInfo(s32 id) {
        return (id < ms_numModelInfos) ? ms_modelInfoPtrs[id] : NULL;
    }
    static C2dEffect* Get2dEffectStore(void) __asm__("FUN_00476898");
    static void Load2dEffects(u32 numEffects, void* effects) __asm__("FUN_001a7d50");
    static void ReInit2dEffects(void) __asm__("FUN_001a7d60");
    static u8 IsBoatModel(s32 id) __asm__("FUN_001a7d68");
    static u8 IsCarModel(s32 id) __asm__("FUN_001a7e08");
    static u8 IsTrainModel(s32 id) __asm__("FUN_001a7ea0");
    static u8 IsBikeModel(s32 id) __asm__("FUN_001a7f38");
    static u8 IsBmxModel(s32 id) __asm__("FUN_001a7fd0");
    static u8 IsHeliModel(s32 id) __asm__("FUN_001a8068");
    static u8 IsPlaneModel(s32 id) __asm__("FUN_001a8100");
    static void Load(u32 numModelInfos, CBaseModelInfo** modelInfos) __asm__("FUN_001a8198");
};

inline C2dEffect* CBaseModelInfo::Get2dEffect(s32 index) const {
    if (m_2dEffectsID >= 0) {
        return &CModelInfo::Get2dEffectStore()[m_2dEffectsID + index];
    }
    return NULL;
}

extern "C" {
    extern u8* gpModelIndices __asm__("D_0048A040");
}

#endif
