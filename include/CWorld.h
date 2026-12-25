#ifndef CWORLD_H
#define CWORLD_H

#include "common.h"
#include "CPtrList.h"
#include "CVector.h"

#ifndef RWRGBAREAL_DEFINED
#define RWRGBAREAL_DEFINED
struct RwRGBAReal {
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
};
#endif

class CEntity;
class CPed;
class CVehicle;
struct CColPoint;

extern u16 ms_nCurrentScanCode __asm__("D_00486468");
extern "C" {
    extern u8 D_004CD2D1;
}

struct CWorldLevel {
    u8 m_pad000[0x1C];
    /* 0x1C */ void* m_pWrldImage;
};

class CWorld {
public:
    static u8 bIncludeBikers __asm__("D_004CD2D3");
    static CPtrNodeDoubleLink* ms_listMovingEntityPtrs __asm__("D_004E4AA0");
    static inline bool NoMoreCollisionTorque() { return D_004CD2D1 != 0; }
    static inline s32 GetSectorIndexX(f32 x) { return (s32)(x * 0.0125f + 30.0f); }
    static inline s32 GetSectorIndexY(f32 y) { return (s32)(y * 0.0125f + 25.0f); }
    static inline CSector* GetSector(s32 x, s32 y) { return ::CWorld_GetSector(x, y); }
    static void CWorld_ClearScanCodes() __asm__("FUN_001943b8");
    static inline u16 GetCurrentScanCode() { return ms_nCurrentScanCode; }
    static inline void AdvanceCurrentScanCode() {
        if (ms_nCurrentScanCode < 0xFFFF) {
            ms_nCurrentScanCode++;
        } else {
            CWorld_ClearScanCodes();
            ms_nCurrentScanCode = 1;
        }
    }

    static s32 GetIsLineOfSightClear(const CVectorPad* p1, const CVectorPad* p2, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 doSeeThroughCheck, s32 ignoreSomeObjects = 0, s32 ignoreCameraObjects = 0) __asm__("FUN_0018fc88");
    static s32 ProcessLineOfSight(const CVectorPad* point1, const CVectorPad* point2,
                                  CColPoint* colPoint, CEntity** entity,
                                  s32 checkBuildings, s32 checkVehicles, s32 checkPeds,
                                  s32 checkObjects, s32 checkDummies, s32 ignoreSeeThrough,
                                  s32 ignoreSomeObjects, s32 ignoreShootThrough,
                                  s32 ignoreCameraObjects) __asm__("FUN_001908c0");
    static CEntity* TestSphereAgainstWorld(f32 radius, const CVectorPad* pos, CEntity* entityToIgnore,
                                           s32 checkBuildings, s32 checkVehicles, s32 checkPeds,
                                           s32 checkObjects, s32 checkDummies, s32 ignoreSomeObjects,
                                           s32 checkCameraObjects, s32 ignoreStreetLights) __asm__("FUN_00197908");
    static s32 FindObjectsKindaColliding(const CVectorPad* pos, f32 radius, s32 check2DOnly, s16* nCollidingEntities, s32 maxEntities, CEntity** entities, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies) __asm__("FUN_00195380");
    static s32 ProcessVerticalLine(f32 z, const CVectorPad* pos, CColPoint* outColPoint, CEntity** outEntity, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 seeThrough, void* poly, s32 ignore) __asm__("FUN_001921a0");
    static f32 FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_001967f8");
    static f32 FindRoofZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_00196898");
};

extern "C" {
    extern u8* pAmbient __asm__("D_004864D0");
    extern u8* pDirect __asm__("D_004864D4");
    extern RwRGBAReal AmbientLightColourForFrame __asm__("D_004E5BB8");
    extern RwRGBAReal AmbientLightColourForFrame_PedsCarsAndObjects __asm__("D_004E5BC8");
#ifndef CWORLD_NO_FIND_PLAYER
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    CVectorPad* FindPlayerCentreOfWorldForPlayer(s32 playerId) __asm__("FUN_0024a458");
#endif
}

#ifndef CWORLD_NO_FIND_PLAYER
void FindPlayerCoors(CVectorPad* outPos) __asm__("FUN_0024a150");
CVectorPad FindPlayerCoors(void) __asm__("FUN_0024a150");
#endif

#endif /* CWORLD_H */
