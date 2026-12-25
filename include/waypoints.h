#ifndef WAYPOINTS_H
#define WAYPOINTS_H

#include "common.h"
#include "CVector.h"
#include "CRGBA.h"

struct CWaypointTrail {
    u16 count;
    u16 pad;
    f32 pos[32][2];
    f32 timer[32];
};

struct sRadarTrace {
    u32 m_nColor;           // 0x00
    s32 m_eBlipType;        // 0x04
    s32 m_nEntityHandle;    // 0x08
    s32 m_unk0C;            // 0x0C
    CVectorPad m_vecPos;    // 0x10
    union {
        struct {
            u32 m_bUnused0 : 1;     // 0x20 bit 0
            u32 m_bDim : 1;         // 0x20 bit 1
            u32 m_bInUse : 1;       // 0x20 bit 2
            u32 m_bShortRange : 1;  // 0x20 bit 3
            u32 m_bFriendly : 1;    // 0x20 bit 4
            u32 m_eBlipDisplay : 3; // 0x20 bits 5..7
        };
        u32 m_nFlags;               // 0x20
    };
    f32 m_fRadius;          // 0x24
    u8 m_nScale;            // 0x28
    u8 m_nSprite;           // 0x29
    u16 m_BlipIndex;        // 0x2A
    u8 m_nLegend;           // 0x2C
    u8 m_pad2D[3];          // 0x2D..0x2F
};

struct sRadarLegendEntry {
    s16 m_nSprite;  // 0x00
    u16 m_pad02;    // 0x02
    CRGBA m_Color;  // 0x04
};

struct sRadarMapEntry {
    sRadarMapEntry* m_pNext;    // 0x00
    sRadarMapEntry* m_pPrev;    // 0x04
    void* m_pObject;            // 0x08
};

struct CRadarSprite {
    void* m_pTexture; // 0x00
};

struct sRadarTrailPoint {
    f32 x; // 0x00
    f32 y; // 0x04
};

struct CRadar {
    u8 m_pad000[8];                     // 0x0000..0x0007
    void* m_pVTable;                    // 0x0008
    sRadarLegendEntry m_MapLegend[75];  // 0x000C..0x0263
    u8 m_bLegendRedBlipShown;           // 0x0264 (red arrow legend already shown)
    u8 m_bLegendGreenBlipShown;         // 0x0265 (green arrow legend already shown)
    u8 m_bLegendBlueBlipShown;          // 0x0266 (light-blue blip legend already shown)
    u8 m_pad267;                        // 0x0267
    u16 m_nMapLegendCounter;            // 0x0268
    u16 m_pad26A;                       // 0x026A
    CRGBA m_ArrowBlipColour1;           // 0x026C
    CRGBA m_ArrowBlipColour2;           // 0x0270
    u8 m_pad274[0x0C];                  // 0x0274..0x027F
    sRadarTrace m_RadarTrace[75];       // 0x0280..0x108F
    sRadarTrailPoint m_aRadarTrailPoints[3][100]; // 0x1090..0x19EF
    CRadarSprite m_RadarSprites[54];    // 0x19F0..0x1AC7
    f32 m_fRadarRange;                  // 0x1AC8
    f32 m_fCustomRadarRange;            // 0x1ACC
    u8 m_nRadarAlpha;                   // 0x1AD0
    u8 m_pad1AD1[3];                    // 0x1AD1..0x1AD3
    s32 m_bHudMessageActive;            // 0x1AD4
    u8 m_bDrawPlayerMarker;             // 0x1AD8
    u8 m_bFrontendOpen;                 // 0x1AD9 (set while the frontend menu is up)
    u8 m_pad1ADA[2];                    // 0x1ADA..0x1ADB
    f32 m_fMapCentreX;                  // 0x1ADC
    f32 m_fMapCentreY;                  // 0x1AE0
    f32 m_fMapZoom;                     // 0x1AE4
    u8 m_pad1AE8[8];                    // 0x1AE8..0x1AEF
    CVectorPad m_vecRadarOrigin;        // 0x1AF0..0x1AFF
    CVectorPad m_vecRadarOriginPrev;    // 0x1B00..0x1B0F
    u32 m_nUnk1B10;                     // 0x1B10
    sRadarMapEntry* m_pMapEntityList;   // 0x1B14
    void** m_apMapSectionTex;           // 0x1B18
    u8 m_aMapSectionCache[4];           // 0x1B1C..0x1B1F

    s32 GetBlipIndex(s32 thread) __asm__("FUN_00110e78");
    void SetRadarRange(f32 range) __asm__("FUN_00111128");
    s32 SetCoordBlip(s32 type, CVector* pos, s32 colour, s32 display) __asm__("FUN_00114f00");
    s32 SetShortRangeCoordBlip(s32 type, CVector* pos, s32 colour, s32 display) __asm__("FUN_00115150");
    s32 SetEntityBlip(s32 type, s32 handle, s32 colour, s32 display) __asm__("FUN_001151e0");
    void ClearBlipForEntity(s32 type, s32 handle) __asm__("FUN_001152e8");
    void ClearBlip(s32 blip) __asm__("FUN_001153b0");
    void ClearAllBlips(void) __asm__("FUN_00115430");
    void ChangeBlipColour(s32 blip, s32 colour) __asm__("FUN_001154c8");
    void ChangeBlipBrightness(s32 blip, s32 bright) __asm__("FUN_00115518");
    void ChangeBlipDisplay(s32 blip, s32 display) __asm__("FUN_00115590");
    void ChangeBlipScale(s32 blip, s32 scale) __asm__("FUN_001155e8");
    void SetBlipSprite(s32 blip, s32 sprite) __asm__("FUN_00115650");
};

struct sWaypointMapNode {
    u32 m_color;                // 0x00
    sWaypointMapNode* m_parent; // 0x04
    sWaypointMapNode* m_left;   // 0x08
    sWaypointMapNode* m_right;  // 0x0C
    s32 m_key;                  // 0x10
    union {
        struct {
            u32 m_pad14;        // 0x14
            s32 m_value;        // 0x18
        };
        u64 m_value64;          // 0x14..0x1B (unaligned)
    } __attribute__((packed));
};

struct sWaypointMap {
    u32 m_unk00;                // 0x00
    sWaypointMapNode* m_head;   // 0x04
    u32 m_size;                 // 0x08
    u8 m_unk0C;                 // 0x0C
    u8 m_pad0D[3];              // 0x0D..0x0F
};

struct sWaypointEntry {
    u16 m_nId;                  // 0x00
    u16 m_nType;                // 0x02
    u8 m_pad04[12];             // 0x04..0x0F
    CVectorPad m_vecPos;        // 0x10
    CVectorPad m_vecDir;        // 0x20
    CVectorPad m_vecRight;      // 0x30
    f32 m_fUnk40;               // 0x40
    u8 m_nFlags[4];             // 0x44..0x47
    f32 m_fUnk48;               // 0x48
    u32 m_nUnk4C;               // 0x4C
    u32 m_nUnk50;               // 0x50
    u8 m_pad54[12];             // 0x54..0x5F
};

struct sWaypointData {
    u16 m_nHeader;              // 0x00
    u8 m_nUnk02;                // 0x02
    u8 m_pad03;                 // 0x03
    union {
        u16 m_nType;            // 0x04
        u16 m_nId;              // 0x04
    };
    CVector m_vecPos;           // 0x06
    CVector m_vecDir;           // 0x12
    CVector m_vecRight;         // 0x1E
    f32 m_fUnk2A;               // 0x2A
    u32 m_nFlags;               // 0x2E
    f32 m_fUnk32;               // 0x32
    u32 m_nUnk36;               // 0x36
    u32 m_nUnk3A;               // 0x3A
} __attribute__((packed));

struct sWaypointManager {
    union {
        u32 m_unk00;            // 0x00
        struct {
            u16 m_nNextId;      // 0x00
            u16 m_pad02;        // 0x02
        };
    };
    sWaypointMap m_map;         // 0x04..0x13
    sWaypointEntry** m_begin;   // 0x14
    sWaypointEntry** m_end;     // 0x18
    u32 m_unk1C;                // 0x1C
    sWaypointEntry** m_capEnd;  // 0x20
    u32 m_unk24;                // 0x24
};

extern "C" {
    extern CRadar* gRadar __asm__("D_0048F548");
}

#endif
