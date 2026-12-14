#ifndef CGTAG_H
#define CGTAG_H

#include "common.h"

#define GTAG_MAGIC       0x47544147 /* 'GTAG' */
#define GTAG_VERSION     1
#define GTAG_BUFFER_SIZE 0x68B000

struct GtagTimeCycleBlock {
    u32 data[0x3380 / 4];
} __attribute__((aligned(16)));

struct GtagHeader {
    u32 magic;
    u32 version;
    void* data;
};

enum GtagTableIndex {
    GTAG_PATHS                = 0,
    GTAG_BUILDING_POOL        = 1,
    GTAG_TREADABLE_POOL       = 2,
    GTAG_DUMMY_POOL           = 3,
    GTAG_ENTRY_INFO_NODE_POOL = 4,
    GTAG_PTR_NODE_POOL        = 5,
    GTAG_MODEL_INFOS_COUNT    = 6,
    GTAG_MODEL_INFOS          = 7,
    GTAG_COL_STORE            = 8,
    GTAG_STREAMING_INFO       = 9,
    GTAG_THE_ZONES            = 10,
    GTAG_WORLD_SECTORS        = 11,
    GTAG_WORLD_LISTS          = 12,
    GTAG_2D_EFFECTS_COUNT     = 13,
    GTAG_2D_EFFECTS           = 14,
    GTAG_SPECIAL_MODELS       = 15,
    GTAG_MODEL_DATA_B         = 16,
    GTAG_MODEL_DATA_A         = 17,
    GTAG_AUDIO_POOL           = 18,
    GTAG_AUDIO_DATA           = 19,
    GTAG_WEAPON_MODELS        = 20,
    GTAG_OBJECT_DATA          = 21,
    GTAG_RENDER_DATA          = 22,
    GTAG_STREAMING            = 23,
    GTAG_ANIM_MANAGER         = 24,
    GTAG_AUDIO_MGR            = 25,
    GTAG_CARGEN_A             = 26,
    GTAG_CARGEN_B             = 27,
    GTAG_PED_TYPES            = 28,
    GTAG_PLAYER_SKINS         = 29,
    GTAG_CULL_ZONES_COUNT     = 30,
    GTAG_CULL_ZONES           = 31,
    GTAG_TEXT_KEYS            = 32,
    GTAG_TEXT_DATA            = 33,
    GTAG_STUNT_JUMPS          = 34,
    GTAG_WEATHER_TABLE        = 35,
    GTAG_WATER_LEVELS         = 36,
    GTAG_TIMECYCLE            = 37,
    GTAG_CAR_GROUPS           = 38,
    GTAG_PARTICLE_DATA        = 39,
    GTAG_WEAPON_INFO          = 40,
    GTAG_HUD                  = 41,
    GTAG_SPECIAL_FX           = 42,
    GTAG_GAME_STATE           = 43,
    GTAG_PLANE_MANAGER        = 46,
    GTAG_MENU_MANAGER         = 48,
    GTAG_MODEL_INFO           = 49, /* 0x31 */
    GTAG_ANIM_GROUPS          = 50, /* 0x32 */
    GTAG_ESCALATORS           = 51,
    GTAG_ESCALATORS_COUNT     = 52,
    GTAG_FONT_C               = 53,
    GTAG_FONT_A               = 54,
    GTAG_FONT_B               = 55,
    GTAG_RADAR                = 56
};

class CGTag {
public:
    static s32 Load(void) __asm__("FUN_003321f0");
    static s32 Unload(void) __asm__("FUN_003325f0");
};

#endif /* CGTAG_H */
