#include "common.h"
#include "CAutomobile.h"
#include "CCamera.h"
#include "CCollision.h"
#include "CCoronas.h"
#include "CModelInfo.h"
#include "CPathFind.h"
#include "CPed.h"
#include "CTimeCycle.h"
#include "CWorld.h"
#include "FrontendXtra.h"
#include "RwTexture.h"
#include "TiXml.h"

struct FlareDef {
    f32 position;
    f32 size;
    s16 red;
    s16 green;
    s16 blue;
    s16 alpha;
    s16 texture;
};

extern "C" {
    extern void* gFrontendWidgetVtbl[] __asm__("D_00490630");
    extern const char gEmptyStr[] __asm__("D_004B0600");
    extern const char gAttrX[] __asm__("D_004B0678");
    extern const char gAttrY[] __asm__("D_004B0680");
    extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern f32 WetRoads __asm__("D_004CD13C");
    extern f32 Foggyness __asm__("D_004CD14C");
    extern CEntity* CWorld_pIgnoreEntity __asm__("D_004CD184");
    extern f32 Wind __asm__("D_004CD2A4");
    extern f32 CloudCoverage __asm__("D_004CD2C8");
    extern s32 CCoronas_SunBlockedByClouds __asm__("D_004878AC");
    extern s32 D_004878B0;
    extern s32 D_00487A20;
    extern s32 D_0048839C;
    extern FlareDef D_004878B8[];
    extern FlareDef D_00487958[];
    extern void* gpCoronaTexture[9] __asm__("D_00487758");
    extern void** D_00487764;
    extern void* Scene_camera __asm__("D_0051E490");
    extern CRegisteredCorona CCoronas_aCoronas[56] __asm__("D_00512560");
    extern RwIm2DVertex D_005144E0[2];
    extern CTimeCycle* gTimeCycle __asm__("D_00486838");
    extern const s32 D_004B072C;
    extern const s32 D_004B0730;
    extern const s32 D_004B0734;
    extern const s32 D_004B0738;
    extern RwIm3DVertexStub TempBufferRenderVertices[] __asm__("D_00709650");
    extern u16 TempBufferRenderIndexList[] __asm__("D_0070C650");
    extern s32 TempBufferIndicesStored __asm__("D_0070CE50");
    extern s32 TempBufferVerticesStored __asm__("D_0070CE54");

    void InitFXString(FXString* out, const char* str, void* allocTmp) __asm__("FUN_00471070");
    void ThrowStringLengthError(void* str) __asm__("FUN_00470f88");
    void* StlPoolAlloc(u32 size) __asm__("FUN_0046fc98");
    void StlPoolFree(void* ptr, u32 size) __asm__("FUN_0046fcf0");
    void* AllocMemory(u32 size) __asm__("FUN_002bd148");
    void FreeMemory(void* ptr, ...) __asm__("FUN_002bd1a8");
    void* MemMoveBytes(void* dst, const void* src, u32 len) __asm__("FUN_0045cebc");
    void MakeXmlTokenString(FXString* out, s32 token, s32 unk) __asm__("FUN_003e29f8");
    TiXmlNode* TiXmlFirstChildByName(TiXmlNode* node, const char* name) __asm__("FUN_00387ad0");
    const char* TiXmlGetAttribute(TiXmlElement* elem, const char* name) __asm__("FUN_00387e40");
    s32 ParseIntStr(const char* str) __asm__("FUN_004605f0");
    u64 ParseDoubleStr(const char* str) __asm__("FUN_004605d0");
    f32 DoubleToFloat(u64 val) __asm__("FUN_004453a8");
    s32 FUN_0034a220(CPhysical* phys);
    s32 CWorld_GetIsLineOfSightClear(const CVectorPad* p1, const CVectorPad* p2, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 doSeeThroughCheck, s32 unk8, s32 unk9) __asm__("FUN_0018fc88");
    s32 CWorld_ProcessVerticalLine(f32 z, const CVectorPad* pos, void* outColPoint, void* outEntity, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 seeThrough, void* poly, s32 ignore) __asm__("FUN_001921a0");
    void* CWorld_TestSphereAgainstWorld(f32 radius, const CVectorPad* pos, CEntity* ignore, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 doSeeThroughCheck, s32 unk9, s32 unk10) __asm__("FUN_00197908");
    s32 CCamera_GetLookDirection(CCamera* cam) __asm__("FUN_003774a8");
    void SnapPosToGroundZ(CVectorPad* pos, s32 unk) __asm__("FUN_00406ef8");
    s32 FindNodeClosestToCoors(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 ignoreSelected, s32 bWaterPath, s32 extra) __asm__("FUN_00268880");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    void RwRenderStateSet(s32 state, s32 value) __asm__("FUN_00175198");
    s32 CSprite_CalcScreenCoors(const CVectorPad* pos, CVectorPad* screenPos, f32* w, f32* h, s32 checkSize) __asm__("FUN_0039fc48");
    f32 RwCameraGetNearClipPlane(void* camera) __asm__("FUN_0018f448");
    f32 RwCameraGetFarClipPlane(void* camera) __asm__("FUN_0018f3f8");
    void CSprite_RenderBufferedOneXLUSpriteClipped(f32 x, f32 y, f32 z, f32 halfW, f32 halfH, f32 recipz, u8 r, u8 g, u8 b, u8 a, u8 unk) __asm__("FUN_0039ff48");
    void CSprite_RenderBufferedOneXLUSprite(f32 x, f32 y, f32 z, f32 halfW, f32 halfH, f32 recipz, u8 r, u8 g, u8 b, s16 a, u8 unk) __asm__("FUN_003a03a8");
    void FUN_003a0d08(f32 x, f32 y, f32 z, f32 halfW, f32 halfH, f32 recipz, f32 angle, u8 r, u8 g, u8 b, s16 a, u8 unk, s32 unk2);
    void FUN_003a12b0(f32 x, f32 y, f32 z, f32 halfW, f32 halfH, f32 recipz, f32 angle, u8 r, u8 g, u8 b, s16 a, u8 unk, s32 unk2);
    u32 RwIm2DRenderLine(RwIm2DVertex* verts, u32 numVerts, s32 a, s32 b) __asm__("FUN_002fbd78");
    s32 RwIm3DTransform(void* verts, s32 numVerts, u32 ltm, s32 flags) __asm__("FUN_002fbfa8");
    void RwIm3DRenderIndexedPrimitive(s32 primType, void* indices, s32 numIndices) __asm__("FUN_002fc2e8");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");
    void SetFrictionMoveSpeed(CPhysical* phys, const CVectorPad* v) __asm__("FUN_003562c0");
    s32 IsOnItsSide(CVehicle* veh) __asm__("FUN_003e98c8");
    void CPed_GetPositionToOpenCarDoor(CVectorPad* out, CVehicle* veh, s32 door, CPed* ped) __asm__("FUN_00303800");
    void CSprite_FlushSpriteBuffer(void) __asm__("FUN_0039fde8");

    s32 FUN_00279ba0(CFrontendWidget* self, TiXmlNode* xmlNode);
    s32 FUN_0027a2a8(void* ped);
    s32 FUN_0027b008(void* ped);
    void FUN_0027c418(void);
    void FUN_0027cfb8(void);
    void FUN_0027d488(void);
}

static inline void FreeFXString(FXString* str) {
    char* begin = str->m_pBegin;
    u32 size = (u32)(str->m_pCap - begin);
    if (begin != NULL) {
        if (size >= 0x101) {
            FreeMemory(begin, size);
        } else {
            StlPoolFree(begin, size);
        }
    }
}

CFrontendWidget::CFrontendWidget() {
    u8 allocTmp[16];
    m_vtable = gFrontendWidgetVtbl;
    InitFXString(&m_name, gEmptyStr, allocTmp);
    m_bVisible = 1;
    m_fAlpha = 1.0f;
    m_x = 0;
    m_y = 0;
    m_w = 0;
    m_h = 0;
}

void CFrontendWidget::Destroy(u32 flags) {
    m_vtable = gFrontendWidgetVtbl;
    FreeFXString(&m_name);
    if (flags & 1) {
        FreeMemory(this);
    }
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
static inline void AssignFXString(FXString* dst, const FXString* src) {
    if (src != dst) {
        char* dstIt = dst->m_pBegin;
        char* srcIt = src->m_pBegin;
        for (; srcIt != src->m_pEnd; srcIt++) {
            if (dstIt == dst->m_pEnd) {
                u32 rem = (u32)(src->m_pEnd - srcIt);
                u32 curLen = (u32)(dst->m_pEnd - dst->m_pBegin);
                if (!(rem < 0xFFFFFFFF && curLen <= (u32)(-rem - 2))) {
                    ThrowStringLengthError(dst);
                }
                if ((u32)(dst->m_pCap - dst->m_pBegin) - 1 < curLen + rem) {
                    u32 add = (rem > curLen) ? rem : curLen;
                    u32 cap = curLen + add + 1;
                    char* newBuf = NULL;
                    if (cap != 0) {
                        newBuf = (cap < 0x101) ? (char*)StlPoolAlloc(cap) : (char*)AllocMemory(cap);
                    }
                    char* out = newBuf;
                    if (dst->m_pEnd != dst->m_pBegin) {
                        out = (char*)MemMoveBytes(newBuf, dst->m_pBegin, curLen) + curLen;
                    }
                    if (src->m_pEnd != srcIt) {
                        u32 copyLen = (u32)(src->m_pEnd - srcIt);
                        out = (char*)MemMoveBytes(out, srcIt, copyLen) + copyLen;
                    }
                    *out = '\0';
                    FreeFXString(dst);
                    dst->m_pEnd = out;
                    dst->m_pCap = newBuf + cap;
                    dst->m_pBegin = newBuf;
                } else {
                    char* rest = srcIt + 1;
                    if (src->m_pEnd != rest) {
                        MemMoveBytes(dst->m_pEnd + 1, rest, (u32)(src->m_pEnd - rest));
                    }
                    dst->m_pEnd[rem] = '\0';
                    *dst->m_pEnd = *srcIt;
                    dst->m_pEnd += rem;
                }
                return;
            }
            *dstIt++ = *srcIt;
        }
        srcIt = dst->m_pEnd;
        if (dstIt != srcIt) {
            MemMoveBytes(dstIt, srcIt, 1);
            dst->m_pEnd -= (u32)(srcIt - dstIt);
        }
    }
}

static inline TiXmlNode* FindXmlTokenChild(TiXmlNode* parent, s32 token) {
    FXString tagName;
    MakeXmlTokenString(&tagName, token, 0);
    TiXmlNode* child = TiXmlFirstChildByName(parent, tagName.m_pBegin);
    FreeFXString(&tagName);
    return child;
}

static inline const char* ReadXmlTokenAttribute(TiXmlElement* elem, s32 token) {
    FXString attrName;
    MakeXmlTokenString(&attrName, token, 0);
    const char* value = TiXmlGetAttribute(elem, attrName.m_pBegin);
    FreeFXString(&attrName);
    return value;
}

s32 CFrontendWidget::LoadFromXml(TiXmlNode* xmlNode) {
    u8 allocTmp[16];

    TiXmlNode* nameNode = FindXmlTokenChild(xmlNode, 0x87);
    TiXmlNode* nameChild = nameNode->firstChild;
    const char* nameText = (nameChild->value.m_cap == 0) ? gEmptyStr : nameChild->value.m_data;
    FXString nameStr;
    InitFXString(&nameStr, nameText, allocTmp);
    AssignFXString(&m_name, &nameStr);
    FreeFXString(&nameStr);

    TiXmlElement* posElem = (TiXmlElement*)FindXmlTokenChild(xmlNode, 0x89);
    s32 x = ParseIntStr(TiXmlGetAttribute(posElem, gAttrX));
    s32 y = ParseIntStr(TiXmlGetAttribute(posElem, gAttrY));
    m_x = x;
    m_y = y;

    TiXmlElement* visElem = (TiXmlElement*)FindXmlTokenChild(xmlNode, 0x8A);
    if (visElem != NULL) {
        s32 visible = ParseIntStr(ReadXmlTokenAttribute(visElem, 0xAD));
        m_bVisible = (visible != 0) ? 1 : 0;
    }

    TiXmlElement* sizeElem = (TiXmlElement*)FindXmlTokenChild(xmlNode, 0x8B);
    s32 w = ParseIntStr(ReadXmlTokenAttribute(sizeElem, 0xB1));
    s32 h = ParseIntStr(ReadXmlTokenAttribute(sizeElem, 0xB2));
    m_h = h;
    m_w = w;

    TiXmlNode* alphaNode = FindXmlTokenChild(xmlNode, 0x8C);
    if (alphaNode != NULL) {
        TiXmlNode* alphaChild = alphaNode->firstChild;
        if (alphaChild != NULL) {
            const char* alphaText = (alphaChild->value.m_cap == 0) ? gEmptyStr : alphaChild->value.m_data;
            f32 alpha = DoubleToFloat(ParseDoubleStr(alphaText));
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            m_fAlpha = alpha;
        }
    }
    return 1;
}

extern "C" s32 FUN_00279ba0(CFrontendWidget* self, TiXmlNode* xmlNode) {
    return self->LoadFromXml(xmlNode);
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_00279ba0);
#endif

INCLUDE_ASM("asm/nonmatchings/eventlist2", func_0027A1A4);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPed::IsExitPosClear(CPhysical* phys, CVehicle* veh, const CVectorPad* vehPos, const CVectorPad* testPos) {
    CColPoint colPoint;
    CEntity* hitEntity;
    if (phys->CheckCollision() != 0) {
        return 0;
    }
    if (CWorld::GetIsLineOfSightClear(vehPos, testPos, 1, 0, 0, 1, 0, 0, 0, 0) == 0) {
        return 0;
    }
    if (!veh->m_bIsInWater) {
        s32 vehType = veh->m_vehType;
        if (vehType != 5 && vehType != 4 && vehType != 2) {
            if (CWorld::ProcessVerticalLine(testPos->z - 12.0f, testPos, &colPoint, &hitEntity, 1, 0, 0, 1, 0, 0, NULL, 0) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027a1a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
static inline bool CheckPedCollisionPos(CPed* ped, CVehicle* veh, const CVectorPad& vehPos, const CVectorPad& testPos) {
    ped->m_matrix.SetTranslate(testPos);
    return CPed::IsExitPosClear(ped, veh, &vehPos, &testPos) != 0;
}

bool CPed::PositionPedOutOfCollision() {
    CVehicle* veh = m_pMyVehicle;
    if (veh == NULL) {
        veh = m_pLastVehicle;
        if (veh == NULL) {
            return false;
        }
    }
    if (bDonePositionOutOfCollision) {
        return true;
    }

    CColModel* vehCol = ms_modelInfoPtrs[veh->m_nModelIndex]->GetColModel();
    CVectorPad vehPos = veh->GetPosition();
    CVectorPad ourPos = GetPosition();
    bool foundAPos = false;

    CWorld_pIgnoreEntity = veh;
    m_bFlag9 = 0;
    m_bJustCheckCollision = 1;
    CVectorPad zeroVec(0.0f, 0.0f, 0.0f);
    ::SetFrictionMoveSpeed(this, &zeroVec);

    if (IsOnItsSide(veh) != 0) {
        CVectorPad newPos = vehPos;
        newPos.z += vehCol->m_boundBox.m_vecMax.x + 1.04f;
        foundAPos = CheckPedCollisionPos(this, veh, vehPos, newPos);
    } else if (m_vehDoor != 0) {
        CVectorPad doorPos;
        CPed_GetPositionToOpenCarDoor(&doorPos, veh, m_vehDoor, this);
        CVectorPad savedPos = GetPosition();
        foundAPos = CheckPedCollisionPos(this, veh, vehPos, doorPos);
        m_matrix.SetTranslate(savedPos);
    }

    f32 vehRelativeExitX = vehCol->m_boundBox.m_vecMin.x - 0.355f;
    if (m_vehDoor == 8 || m_vehDoor == 9) {
        vehRelativeExitX = vehCol->m_boundBox.m_vecMax.x + 0.355f;
    }

    if (!foundAPos) {
        CVectorPad diff(ourPos.x - vehPos.x, ourPos.y - vehPos.y, ourPos.z - vehPos.z);
        f32 exitOffset = vehRelativeExitX - (diff.x * veh->m_matrix.right.x + diff.y * veh->m_matrix.right.y + diff.z * veh->m_matrix.right.z);
        CVectorPad newPos(
            ourPos.x + exitOffset * veh->m_matrix.right.x,
            ourPos.y + exitOffset * veh->m_matrix.right.y,
            ourPos.z + exitOffset * veh->m_matrix.right.z);
        foundAPos = CheckPedCollisionPos(this, veh, vehPos, newPos);
    }

    if (!foundAPos) {
        f32 minY = vehCol->m_boundBox.m_vecMin.y;
        f32 ySection = (vehCol->m_boundBox.m_vecMax.y - minY) * 0.33333334f;
        for (s32 i = 0; i < 4; i++) {
            f32 fwdMult = minY + (f32)i * ySection;
            CVectorPad newPos(
                vehPos.x + vehRelativeExitX * veh->m_matrix.right.x + fwdMult * veh->m_matrix.up.x,
                vehPos.y + vehRelativeExitX * veh->m_matrix.right.y + fwdMult * veh->m_matrix.up.y,
                vehPos.z + vehRelativeExitX * veh->m_matrix.right.z + fwdMult * veh->m_matrix.up.z);
            if (CheckPedCollisionPos(this, veh, vehPos, newPos)) {
                foundAPos = true;
                break;
            }
        }
    }

    if (!foundAPos) {
        f32 backMult = vehCol->m_boundBox.m_vecMin.y - 0.355f;
        CVectorPad newPos(
            vehPos.x + backMult * veh->m_matrix.up.x,
            vehPos.y + backMult * veh->m_matrix.up.y,
            vehPos.z + backMult * veh->m_matrix.up.z);
        foundAPos = CheckPedCollisionPos(this, veh, vehPos, newPos);
    }

    if (!foundAPos) {
        f32 frontMult = vehCol->m_boundBox.m_vecMax.y + 0.355f;
        CVectorPad newPos(
            vehPos.x + frontMult * veh->m_matrix.up.x,
            vehPos.y + frontMult * veh->m_matrix.up.y,
            vehPos.z + frontMult * veh->m_matrix.up.z);
        foundAPos = CheckPedCollisionPos(this, veh, vehPos, newPos);
    }

    if (!foundAPos) {
        f32 yMin = vehCol->m_boundBox.m_vecMin.y;
        CVectorPad newPos(
            vehPos.x - vehRelativeExitX * veh->m_matrix.right.x + yMin * veh->m_matrix.up.x,
            vehPos.y - vehRelativeExitX * veh->m_matrix.right.y + yMin * veh->m_matrix.up.y,
            vehPos.z - vehRelativeExitX * veh->m_matrix.right.z + yMin * veh->m_matrix.up.z);
        foundAPos = CheckPedCollisionPos(this, veh, vehPos, newPos);
    }

    if (!foundAPos) {
        f32 yMax = vehCol->m_boundBox.m_vecMax.y;
        CVectorPad newPos(
            vehPos.x - vehRelativeExitX * veh->m_matrix.right.x + yMax * veh->m_matrix.up.x,
            vehPos.y - vehRelativeExitX * veh->m_matrix.right.y + yMax * veh->m_matrix.up.y,
            vehPos.z - vehRelativeExitX * veh->m_matrix.right.z + yMax * veh->m_matrix.up.z);
        foundAPos = CheckPedCollisionPos(this, veh, vehPos, newPos);
    }

    if (!foundAPos) {
        if (veh->m_vehType == 0) {
            f32 zMax = vehCol->m_boundBox.m_vecMax.z;
            CVectorPad newPos(
                vehPos.x + zMax * veh->m_matrix.at.x,
                vehPos.y + zMax * veh->m_matrix.at.y,
                vehPos.z + zMax * veh->m_matrix.at.z + 1.04f);
            foundAPos = CheckPedCollisionPos(this, veh, vehPos, newPos);
        } else if (veh->m_vehType == 6) {
            if (vehPos.x < -1313.0f && vehPos.x > -1428.0f && vehPos.y < -1196.0f && vehPos.y > -1296.0f) {
                f32 zMax = vehCol->m_boundBox.m_vecMax.z;
                CVectorPad newPos(
                    vehPos.x + zMax * veh->m_matrix.at.x,
                    vehPos.y + zMax * veh->m_matrix.at.y,
                    vehPos.z + zMax * veh->m_matrix.at.z + 1.04f);
                m_matrix.SetTranslate(newPos);
                if (FUN_0034a220(this) == 0) {
                    foundAPos = true;
                }
            }
            if (!foundAPos && vehPos.x < -899.0f && vehPos.x > -911.0f && vehPos.y < -827.0f && vehPos.y > -963.0f) {
                f32 zMax = vehCol->m_boundBox.m_vecMax.z;
                CVectorPad newPos(
                    vehPos.x + zMax * veh->m_matrix.at.x,
                    vehPos.y + zMax * veh->m_matrix.at.y,
                    vehPos.z + zMax * veh->m_matrix.at.z + 1.04f);
                m_matrix.SetTranslate(newPos);
                if (FUN_0034a220(this) == 0) {
                    foundAPos = true;
                }
            }
        }
    }

    CWorld_pIgnoreEntity = NULL;
    m_bFlag9 = 1;
    m_bJustCheckCollision = 0;
    bDonePositionOutOfCollision = 1;
    if (foundAPos) {
        return true;
    }
    return FUN_0027b008(this) != 0;
}

extern "C" s32 FUN_0027a2a8(void* ped) {
    return ((CPed*)ped)->PositionPedOutOfCollision() ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027a2a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPed::PositionPedOutOfCollisionFallback() {
    CVehicle* ent = m_pMyVehicle;
    if (ent == NULL) {
        ent = m_pLastVehicle;
        if (ent == NULL) {
            return false;
        }
    }

    CVectorPad targetPos = ent->GetPosition();
    CVehicle* veh = NULL;
    CVectorPad posNearVeh;
    CVectorPad posSomewhereClose;
    bool putNearVeh = false;
    bool putSomewhereClose = false;
    s32 smallestDistNearVeh = 999;
    s32 smallestDistSomewhereClose = 999;

    CVectorPad potentialPos;
    potentialPos.y = GetPosition().y - 3.5f;
    potentialPos.z = GetPosition().z;

    for (s32 yTry = 0; yTry < 15; yTry++) {
        potentialPos.x = GetPosition().x - 3.5f;

        for (s32 xTry = 14; xTry >= 0; xTry--) {
            SnapPosToGroundZ(&potentialPos, 0);
            CVectorPad diff(potentialPos.x - targetPos.x, potentialPos.y - targetPos.y, potentialPos.z - targetPos.z);
            f32 dist = CVectorSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
            f32 scale = (dist + 0.6f) / dist;
            CVectorPad scaledDiff(diff.x * scale, diff.y * scale, diff.z * scale);
            CVectorPad testPos(targetPos.x + scaledDiff.x, targetPos.y + scaledDiff.y, targetPos.z + scaledDiff.z);
            if (CWorld_GetIsLineOfSightClear(&targetPos, &testPos, 1, 0, 0, 1, 0, 0, 0, 0) != 0) {
                CVectorPad posCopy(potentialPos);
                if (CWorld_TestSphereAgainstWorld(0.6f, &posCopy, this, 1, 0, 0, 1, 0, 0, 0, 0) == NULL) {
                    f32 dx = potentialPos.x - GetPosition().x;
                    f32 dy = potentialPos.y - GetPosition().y;
                    f32 dz = potentialPos.z - GetPosition().z;
                    f32 potentialChangeSqr = dx * dx + dy * dy + dz * dz;
                    CVectorPad posCopy2(potentialPos);
                    veh = (CVehicle*)CWorld_TestSphereAgainstWorld(0.6f, &posCopy2, this, 0, 1, 0, 0, 0, 0, 0, 0);
                    if (veh != NULL) {
                        if (potentialChangeSqr < (f32)smallestDistNearVeh) {
                            posNearVeh = potentialPos;
                            putNearVeh = true;
                            smallestDistNearVeh = (s32)potentialChangeSqr;
                        }
                    } else if (potentialChangeSqr < (f32)smallestDistSomewhereClose) {
                        smallestDistSomewhereClose = (s32)potentialChangeSqr;
                        posSomewhereClose = potentialPos;
                        putSomewhereClose = true;
                    }
                }
            }
            potentialPos.x += 0.5f;
        }
        potentialPos.y += 0.5f;
    }

    if (putSomewhereClose) {
        SetPosn(posSomewhereClose.x, posSomewhereClose.y, posSomewhereClose.z);
        return true;
    }
    if (putNearVeh) {
        CVectorPad vehSize = ms_modelInfoPtrs[veh->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax;
        posNearVeh.z += vehSize.z;
        SetPosn(posNearVeh.x, posNearVeh.y, posNearVeh.z);
        return true;
    }

    s32 foundNode = FindNodeClosestToCoors(999999.9f, gThePaths, &targetPos, 1, 1, 0, 0, 0, 0);
    if (foundNode < 0) {
        return false;
    }

    CVectorPad nodePos = gThePaths->m_pathNodes[foundNode].GetPos();
    SnapPosToGroundZ(&nodePos, 0);
    m_matrix.SetTranslate(nodePos);
    f32 heading = m_matrix.right.y;
    f32 fx = -ent->m_matrix.up.x;
    f32 fy = ent->m_matrix.up.y;
    if (fx != 0.0f || fy != 0.0f) {
        heading = CVectorAtan2(fx, fy);
    }
    SetHeading(heading);
    return true;
}

extern "C" s32 FUN_0027b008(void* ped) {
    return ((CPed*)ped)->PositionPedOutOfCollisionFallback() ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027b008);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPed::PositionAnyPedOutOfCollision() {
    CVehicle* veh = NULL;
    CVectorPad posNearVeh;
    CVectorPad posSomewhereClose;
    bool putNearVeh = false;
    bool putSomewhereClose = false;
    s32 smallestDistNearVeh = 999;
    s32 smallestDistSomewhereClose = 999;

    CVectorPad potentialPos;
    potentialPos.y = GetPosition().y - 3.5f;
    potentialPos.z = GetPosition().z;

    for (s32 yTry = 0; yTry < 15; yTry++) {
        potentialPos.x = GetPosition().x - 3.5f;

        for (s32 xTry = 0; xTry < 15; xTry++) {
            SnapPosToGroundZ(&potentialPos, 0);
            CVectorPad posCopy(potentialPos);
            if (CWorld_TestSphereAgainstWorld(0.6f, &posCopy, this, 1, 0, 0, 1, 0, 0, 0, 0) == NULL) {
                f32 dx = potentialPos.x - GetPosition().x;
                f32 dy = potentialPos.y - GetPosition().y;
                f32 dz = potentialPos.z - GetPosition().z;
                f32 potentialChangeSqr = dx * dx + dy * dy + dz * dz;
                CVectorPad posCopy2(potentialPos);
                veh = (CVehicle*)CWorld_TestSphereAgainstWorld(0.6f, &posCopy2, this, 0, 1, 0, 0, 0, 0, 0, 0);
                if (veh != NULL) {
                    if (potentialChangeSqr < (f32)smallestDistNearVeh) {
                        posNearVeh = potentialPos;
                        putNearVeh = true;
                        smallestDistNearVeh = (s32)potentialChangeSqr;
                    }
                } else if (potentialChangeSqr < (f32)smallestDistSomewhereClose) {
                    smallestDistSomewhereClose = (s32)potentialChangeSqr;
                    posSomewhereClose = potentialPos;
                    putSomewhereClose = true;
                }
            }
            potentialPos.x += 0.5f;
        }
        potentialPos.y += 0.5f;
    }

    if (!putSomewhereClose && !putNearVeh) {
        return false;
    }

    if (putSomewhereClose) {
        SetPosn(posSomewhereClose.x, posSomewhereClose.y, posSomewhereClose.z);
    } else {
        CVectorPad vehSize = ms_modelInfoPtrs[veh->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax;
        posNearVeh.z += vehSize.z;
        SetPosn(posNearVeh.x, posNearVeh.y, posNearVeh.z);
    }
    return true;
}

extern "C" s32 FUN_0027b5d8(void* ped) {
    return ((CPed*)ped)->PositionAnyPedOutOfCollision() ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027b5d8);
#endif

#ifdef NON_MATCHING
static inline bool WarpPedNearPosOffScreen(CPed* ped, const CVectorPad& warpToPos) {
    bool teleported = false;
    CVectorPad distVec(warpToPos.x - ped->GetPosition().x, warpToPos.y - ped->GetPosition().y, warpToPos.z - ped->GetPosition().z);
    f32 halfOfDist = CVectorSqrt(distVec.x * distVec.x + distVec.y * distVec.y + distVec.z * distVec.z) * 0.5f;
    f32 invHalfDist = 1.0f / halfOfDist;
    CVectorPad halfNormalizedDist(distVec.x * invHalfDist, distVec.y * invHalfDist, distVec.z * invHalfDist);

    CVectorPad appropriatePos = ped->GetPosition();
    s32 tryCount = (s32)halfOfDist;
    if (tryCount > 10) {
        tryCount = 10;
    }
    for (s32 i = 0; i < tryCount; i++) {
        appropriatePos.x += halfNormalizedDist.x;
        appropriatePos.y += halfNormalizedDist.y;
        appropriatePos.z += halfNormalizedDist.z;
        CVectorPad zCorrectedPos = appropriatePos;
        SnapPosToGroundZ(&zCorrectedPos, 0);

        f32 diff1 = zCorrectedPos.z - warpToPos.z;
        if (diff1 < 0.0f) diff1 = -diff1;
        f32 diff2 = zCorrectedPos.z - appropriatePos.z;
        if (diff2 < 0.0f) diff2 = -diff2;

        if (diff1 < 3.0f || diff2 < 3.0f) {
            appropriatePos.z = zCorrectedPos.z;
            if (!TheCamera.IsSphereVisible(0.6f, &appropriatePos, &TheCamera.m_cameraMatrix) &&
                CWorld_GetIsLineOfSightClear(&appropriatePos, &warpToPos, 1, 1, 0, 1, 0, 0, 0, 0) != 0) {
                CVectorPad posCopy = appropriatePos;
                if (CWorld_TestSphereAgainstWorld(0.6f, &posCopy, ped, 1, 1, 0, 1, 0, 0, 0, 0) == NULL) {
                    teleported = true;
                    CVectorPad tpPos = appropriatePos;
                    ped->Teleport(tpPos);
                }
            }
        }
    }
    ped->m_leaveCarTimer = m_snTimeInMilliseconds + 3000;
    return teleported;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPed::WarpPedToNearLeaderOffScreen() {
    if (GetIsOnScreen() || m_leaveCarTimer > m_snTimeInMilliseconds) {
        return false;
    }
    CVectorPad warpToPos = m_leader->GetPosition();
    return WarpPedNearPosOffScreen(this, warpToPos);
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027b958);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPed::WarpPedToNearEntityOffScreen(CEntity* warpTo) {
    if (GetIsOnScreen() || m_leaveCarTimer > m_snTimeInMilliseconds) {
        return false;
    }
    CVectorPad warpToPos = warpTo->GetPosition();
    return WarpPedNearPosOffScreen(this, warpToPos);
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027bca8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CRegisteredCorona::Update() {
    if (!registeredThisFrame) {
        alpha = 0;
    }

    if (LOScheck) {
        const CVectorPad& camPos = TheCamera.m_matrix.pos;
        if ((CCoronas_SunBlockedByClouds != 0 && id == CCoronas::SUN_CORONA) ||
            !(camPos.x > -2400.0f && camPos.x < 1600.0f && camPos.y > -2000.0f && camPos.y < 2000.0f) ||
            !(coors.x > -2400.0f && coors.x < 1600.0f && coors.y > -2000.0f && coors.y < 2000.0f) ||
            CWorld_GetIsLineOfSightClear(&coors, &camPos, 1, 0, 0, 0, 0, 0, 0, 0) == 0) {
            f32 next = (f32)fadeAlpha - 15.0f * ms_fTimeStep;
            fadeAlpha = (u8)(next > 0.0f ? next : 0.0f);
            goto done_fade;
        }
    }

    if (offScreen) {
        f32 next = (f32)fadeAlpha - 15.0f * ms_fTimeStep;
        fadeAlpha = (u8)(next > 0.0f ? next : 0.0f);
    } else {
        if (fadeAlpha < alpha) {
            f32 next = (f32)fadeAlpha + 15.0f * ms_fTimeStep;
            f32 target = (f32)alpha;
            fadeAlpha = (u8)(next < target ? next : target);
            if (D_004878B0 != 0) {
                fadeAlpha = alpha;
            }
        } else if (alpha < fadeAlpha) {
            f32 next = (f32)fadeAlpha - 15.0f * ms_fTimeStep;
            f32 target = (f32)alpha;
            fadeAlpha = (u8)(next > target ? next : target);
        }

        if (id == CCoronas::SUN_CORONA) {
            f32 next = CCoronas::LightsMult - ms_fTimeStep * 0.06f;
            CCoronas::LightsMult = next > 0.6f ? next : 0.6f;
        }
    }

done_fade:
    if (fadeAlpha == 0 && !firstUpdate) {
        id = 0;
    }
    firstUpdate = 0;
    registeredThisFrame = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027bff8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCoronas::Update() {
    f32 nextMult = CCoronas::LightsMult + ms_fTimeStep * 0.03f;
    CCoronas::LightsMult = nextMult < 1.0f ? nextMult : 1.0f;

    CCam& cam = TheCamera.Cams[TheCamera.ActiveCam];
    s32 camLook = 0;
    if (cam.LookingLeft) camLook |= 1;
    if (cam.LookingRight) camLook |= 2;
    if (cam.LookingBehind) camLook |= 4;
    if (CCamera_GetLookDirection(&TheCamera) == 0) camLook |= 8;

    if (camLook == D_00487A20) {
        s32 nextB = D_004878B0 - 1;
        D_004878B0 = nextB < 0 ? 0 : nextB;
    } else {
        D_004878B0 = 3;
    }
    D_00487A20 = camLook;

    for (s32 i = 0; i < 56; i++) {
        if (CCoronas_aCoronas[i].id != 0) {
            CCoronas_aCoronas[i].Update();
        }
    }
}

extern "C" void FUN_0027c308(void) {
    CCoronas::Update();
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027c308);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCoronas::Render() {
    RwRenderStateSet(6, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 2);

    for (s16 i = 0; i < 56; i++) {
        CRegisteredCorona& corona = CCoronas_aCoronas[i];
        for (s32 j = 5; j > 0; j--) {
            corona.prevX[j] = corona.prevX[j - 1];
            corona.prevY[j] = corona.prevY[j - 1];
            corona.prevRed[j] = corona.prevRed[j - 1];
            corona.prevGreen[j] = corona.prevGreen[j - 1];
            corona.prevBlue[j] = corona.prevBlue[j - 1];
            corona.hasValue[j] = corona.hasValue[j - 1];
        }
        corona.hasValue[0] = 0;

        if (corona.id == 0 || (corona.fadeAlpha == 0 && corona.alpha == 0)) {
            continue;
        }

        CVectorPad spriteCoors;
        f32 spritew, spriteh;
        if (CSprite_CalcScreenCoors(&corona.coors, &spriteCoors, &spritew, &spriteh, 1) == 0) {
            corona.offScreen = 1;
            corona.sightClear = 0;
            continue;
        }

        corona.offScreen = 0;
        if (spriteCoors.x < 0.0f || spriteCoors.y < 0.0f ||
            spriteCoors.x > (f32)D_004B072C || spriteCoors.y > (f32)D_004B0730) {
            corona.offScreen = 1;
            corona.sightClear = 0;
        } else {
            if (m_snTimeInMilliseconds > corona.lastLOScheck + 2000U) {
                corona.lastLOScheck = m_snTimeInMilliseconds;
                if (corona.drawStreak &&
                    CWorld_GetIsLineOfSightClear(&corona.coors, &TheCamera.Cams[TheCamera.ActiveCam].Source, 1, 1, 0, 0, 0, 1, 0, 0) != 0) {
                    corona.sightClear = 1;
                } else {
                    corona.sightClear = 0;
                }
            }
            if (corona.sightClear) {
                corona.prevX[0] = (s16)(s32)spriteCoors.x;
                corona.prevY[0] = (s16)(s32)spriteCoors.y;
                corona.prevRed[0] = corona.red;
                corona.prevGreen[0] = corona.green;
                corona.prevBlue[0] = corona.blue;
                corona.hasValue[0] = 1;
            }
            if (corona.hasValue[1] != 0) {
                s32 dx = corona.prevX[0] - corona.prevX[1];
                if (dx < 0) dx = -dx;
                s32 dy = corona.prevY[0] - corona.prevY[1];
                if (dy < 0) dy = -dy;
                if ((f32)dx > 50.0f || (f32)dy > 50.0f) {
                    corona.hasValue[0] = 0;
                }
            }
        }

        if (corona.fadeAlpha != 0 && spriteCoors.z < corona.drawDist) {
            f32 recipz = 1.0f / spriteCoors.z;
            f32 fadeDistance = corona.drawDist * 0.5f;
            f32 distanceFade = (spriteCoors.z < fadeDistance) ? 1.0f : (1.0f - (spriteCoors.z - fadeDistance) / fadeDistance);
            s16 totalFade = (s16)((f32)corona.fadeAlpha * distanceFade);

            if (corona.LOScheck == 0) {
                RwRenderStateSet(4, 1);
            } else if (corona.LOScheck == 1) {
                RwRenderStateSet(4, 0);
            }

            if (corona.texture != NULL) {
                f32 clampedZ = (spriteCoors.z < 40.0f) ? spriteCoors.z : 40.0f;
                f32 fogscale = Foggyness * clampedZ * 0.025f + 1.0f;
                if (corona.id == SUN_CORE) {
                    spriteCoors.z = RwCameraGetFarClipPlane(Scene_camera) * 0.95f;
                }
                RwRenderStateSet(1, *(s32*)corona.texture);
                spriteCoors.z -= corona.nearDist;

                if (corona.texture == gpCoronaTexture[8]) {
                    f32 f = 1.0f - corona.someAngle * 0.63661975f;
                    f32 f8 = f * f;
                    f8 = f8 * f8;
                    f8 = f8 * f8;
                    f32 wscale = 6.0f * f8 + 0.5f;
                    f32 hscale = 0.35f - (wscale - 0.5f) * 0.06f;
                    if (hscale < 0.15f) hscale = 0.15f;

                    CSprite_RenderBufferedOneXLUSprite(
                        spriteCoors.x, spriteCoors.y, spriteCoors.z,
                        spritew * corona.size * wscale,
                        spriteh * corona.size * fogscale * hscale,
                        recipz,
                        (s32)((f32)corona.red / fogscale) & 0xFF,
                        (s32)((f32)corona.green / fogscale) & 0xFF,
                        (s32)((f32)corona.blue / fogscale) & 0xFF,
                        totalFade, 0xFF);
                } else if (corona.m_pAttachedTo != NULL) {
                    D_0048839C = 1;
                    FUN_003a12b0(
                        spriteCoors.x, spriteCoors.y, spriteCoors.z,
                        spritew * corona.size * fogscale,
                        spriteh * corona.size * fogscale,
                        recipz, recipz * 20.0f,
                        (s32)((f32)corona.red / fogscale) & 0xFF,
                        (s32)((f32)corona.green / fogscale) & 0xFF,
                        (s32)((f32)corona.blue / fogscale) & 0xFF,
                        totalFade, 0xFF, 1);
                    D_0048839C = 0;
                } else {
                    FUN_003a0d08(
                        spriteCoors.x, spriteCoors.y, spriteCoors.z,
                        spritew * corona.size * fogscale,
                        spriteh * corona.size * fogscale,
                        recipz, recipz * 20.0f,
                        (s32)((f32)corona.red / fogscale) & 0xFF,
                        (s32)((f32)corona.green / fogscale) & 0xFF,
                        (s32)((f32)corona.blue / fogscale) & 0xFF,
                        totalFade, 0xFF, 1);
                }
            }

            if (corona.flareType != 0) {
                FlareDef* flare = NULL;
                switch (corona.flareType) {
                case 1: flare = D_004878B8; break;
                case 2: flare = D_00487958; break;
                }
                while (flare->texture != 0) {
                    RwRenderStateSet(1, *(s32*)gpCoronaTexture[flare->texture + 4]);
                    CSprite_RenderBufferedOneXLUSprite(
                        (f32)D_004B0734 + flare->position * (spriteCoors.x - (f32)D_004B0734),
                        (f32)D_004B0738 + flare->position * (spriteCoors.y - (f32)D_004B0738),
                        spriteCoors.z,
                        4.0f * flare->size * spritew / spriteh,
                        4.0f * flare->size,
                        recipz,
                        ((s32)corona.red * flare->red) >> 8 & 0xFF,
                        ((s32)corona.green * flare->green) >> 8 & 0xFF,
                        ((s32)corona.blue * flare->blue) >> 8 & 0xFF,
                        (s16)((totalFade * flare->alpha) >> 8),
                        0xFF);
                    flare++;
                }
            }
        }
    }

    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(1, 0);

    for (s16 i = 0; i < 56; i++) {
        CRegisteredCorona& corona = CCoronas_aCoronas[i];
        if (corona.id == 0 || !corona.drawStreak) {
            continue;
        }
        for (s16 j = 0; j < 5; j++) {
            if (corona.hasValue[j] == 0 || corona.hasValue[j + 1] == 0) {
                continue;
            }
            s32 alpha1 = (s32)((f32)(6 - j) * 21.333334f);
            s32 alpha2 = (s32)((f32)(5 - j) * 21.333334f);

            D_005144E0[0].x = corona.prevX[j];
            D_005144E0[1].x = corona.prevX[j + 1];
            D_005144E0[0].y = corona.prevY[j];
            D_005144E0[1].y = corona.prevY[j + 1];
            D_005144E0[0].r = (u8)((alpha1 * corona.prevRed[j]) >> 8);
            D_005144E0[0].g = (u8)((alpha1 * corona.prevGreen[j]) >> 8);
            D_005144E0[0].b = (u8)((alpha1 * corona.prevBlue[j]) >> 8);
            D_005144E0[1].r = (u8)((alpha2 * corona.prevRed[j + 1]) >> 8);
            D_005144E0[1].g = (u8)((alpha2 * corona.prevGreen[j + 1]) >> 8);
            D_005144E0[1].b = (u8)((alpha2 * corona.prevBlue[j + 1]) >> 8);
            D_005144E0[0].a = 0xFF;
            D_005144E0[1].a = 0xFF;

            RwIm2DRenderLine(D_005144E0, 2, 0, 1);
        }
    }

    RwRenderStateSet(10, 0);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
}

extern "C" void FUN_0027c418(void) {
    CCoronas::Render();
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027c418);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCoronas::RenderReflections() {
    if (WetRoads <= 0.0f) {
        for (s32 i = 0; i < 56; i++) {
            CCoronas_aCoronas[i].renderReflection = 0;
        }
        return;
    }

    RwRenderStateSet(0xB, 0);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(1, *(s32*)D_00487764);

    u8 colPoint[80];
    CEntity* hitEnt;
    for (s16 i = 0; i < 56; i++) {
        CRegisteredCorona& corona = CCoronas_aCoronas[i];
        if (corona.id == 0) continue;
        if (corona.fadeAlpha == 0 && corona.alpha == 0) continue;
        if (corona.reflection == 0) continue;

        if (corona.renderReflection) {
            if (((m_FrameCounter + i) & 0xF) == 0 &&
                CWorld_ProcessVerticalLine(-1000.0f, &corona.coors, colPoint, &hitEnt, 1, 0, 0, 0, 1, 0, NULL, 0) != 0) {
                corona.heightAboveRoad = corona.coors.z - *(f32*)(colPoint + 8);
            }
        } else {
            if (CWorld_ProcessVerticalLine(-1000.0f, &corona.coors, colPoint, &hitEnt, 1, 0, 0, 0, 1, 0, NULL, 0) != 0) {
                corona.heightAboveRoad = corona.coors.z - *(f32*)(colPoint + 8);
                corona.renderReflection = 1;
            }
        }

        if (corona.renderReflection && corona.heightAboveRoad < 20.0f) {
            if (corona.coors.z - corona.heightAboveRoad <= TheCamera.m_matrix.pos.z) {
                CVectorPad coors = corona.coors;
                coors.z -= 2.0f * corona.heightAboveRoad;
                CVectorPad spriteCoors;
                f32 spritew, spriteh;
                if (CSprite_CalcScreenCoors(&coors, &spriteCoors, &spritew, &spriteh, 1) != 0) {
                    f32 drawDist = 0.75f * corona.drawDist;
                    if (drawDist > 55.0f) drawDist = 55.0f;
                    if (spriteCoors.z < drawDist) {
                        f32 fadeDistance = drawDist * 0.5f;
                        f32 distanceFade;
                        if (spriteCoors.z < fadeDistance) {
                            distanceFade = 1.0f;
                        } else {
                            distanceFade = 1.0f - (spriteCoors.z - fadeDistance) / fadeDistance;
                            if (distanceFade > 1.0f) distanceFade = 1.0f;
                            if (distanceFade < 0.0f) distanceFade = 0.0f;
                        }
                        s16 intensity = (s16)(distanceFade * WetRoads * (20.0f - corona.heightAboveRoad) * 230.0f * ((f32)corona.fadeAlpha * 0.00019607844f));
                        f32 recipz = 1.0f / RwCameraGetNearClipPlane(Scene_camera);
                        CSprite_RenderBufferedOneXLUSpriteClipped(
                            spriteCoors.x, spriteCoors.y, (f32)(s32)0x00FFFFFE,
                            spritew * corona.size * 0.75f,
                            spriteh * corona.size * 2.0f,
                            recipz,
                            ((s32)corona.red * intensity) >> 8 & 0xFF,
                            ((s32)corona.green * intensity) >> 8 & 0xFF,
                            ((s32)corona.blue * intensity) >> 8 & 0xFF,
                            0xFF, 0xFF);
                    }
                }
            }
        }
    }

    CSprite_FlushSpriteBuffer();
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    RwRenderStateSet(10, 0);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 1);
}

extern "C" void FUN_0027cfb8(void) {
    CCoronas::RenderReflections();
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027cfb8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCoronas::RenderSunReflection() {
    const CVectorPad& sunDir = gTimeCycle->m_vecDir[gTimeCycle->m_nCurrentStoredValue];
    if (sunDir.z <= -0.05f) {
        return;
    }

    f32 dz = sunDir.z - 0.25f;
    if (dz < 0.0f) dz = -dz;
    f32 intensity = (0.3f - dz) * 3.333f *
        (1.0f - CloudCoverage) *
        (1.0f - Foggyness) *
        (1.0f - Wind);
    if (intensity <= 0.0f) {
        return;
    }

    intensity *= 0.25f;
    u8 r = (u8)(s32)((f32)(gTimeCycle->m_nCurrentSunCoronaRed + gTimeCycle->m_nCurrentSunCoreRed) * intensity);
    u8 g = (u8)(s32)((f32)(gTimeCycle->m_nCurrentSunCoronaGreen + gTimeCycle->m_nCurrentSunCoreGreen) * intensity);
    u8 b = (u8)(s32)((f32)(gTimeCycle->m_nCurrentSunCoronaBlue + gTimeCycle->m_nCurrentSunCoreBlue) * intensity);

    CVectorPad sunPos(
        sunDir.x * 40.0f + TheCamera.m_matrix.pos.x,
        sunDir.y * 40.0f + TheCamera.m_matrix.pos.y,
        Wind * 0.5f + 6.1f);

    CVectorPad dir = gTimeCycle->m_vecDir[gTimeCycle->m_nCurrentStoredValue];
    dir.z = 0.0f;
    f32 lenSq = dir.x * dir.x + dir.y * dir.y;
    if (lenSq <= 0.0f) {
        dir.x = 1.0f;
    } else {
        f32 inv = 1.0f / CVectorSqrt(lenSq);
        dir.x *= inv;
        dir.y *= inv;
    }

    f32 zOff = 0.3f;
    TempBufferVerticesStored = 0;
    s32 base = TempBufferVerticesStored;
    TempBufferRenderIndexList[0] = (u16)(base + 2);
    TempBufferRenderIndexList[1] = (u16)(base + 1);
    TempBufferRenderIndexList[2] = (u16)base;
    TempBufferRenderIndexList[3] = (u16)(base + 2);
    TempBufferRenderIndexList[4] = (u16)(base + 3);
    TempBufferRenderIndexList[5] = (u16)(base + 1);

    f32 sideY30 = dir.y * 30.0f;
    f32 sideX30 = dir.x * 30.0f;
    f32 fwdX60 = sunPos.x + dir.x * 60.0f;
    f32 fwdY60 = sunPos.y + dir.y * 60.0f;
    f32 initialZ = sunPos.z + 0.3f;

    TempBufferRenderVertices[0].x = sunPos.x + sideY30;
    TempBufferRenderVertices[0].y = sunPos.y - sideX30;
    TempBufferRenderVertices[0].z = initialZ;
    TempBufferRenderVertices[0].u = 0.0f;
    TempBufferRenderVertices[0].v = 1.0f;
    TempBufferRenderVertices[0].r = r;
    TempBufferRenderVertices[0].g = g;
    TempBufferRenderVertices[0].b = b;
    TempBufferRenderVertices[0].a = 0xFF;

    TempBufferRenderVertices[1].x = sunPos.x - sideY30;
    TempBufferRenderVertices[1].y = sunPos.y + sideX30;
    TempBufferRenderVertices[1].z = initialZ;
    TempBufferRenderVertices[1].u = 1.0f;
    TempBufferRenderVertices[1].v = 1.0f;
    TempBufferRenderVertices[1].r = r;
    TempBufferRenderVertices[1].g = g;
    TempBufferRenderVertices[1].b = b;
    TempBufferRenderVertices[1].a = 0xFF;

    TempBufferRenderVertices[2].x = fwdX60 + sideY30;
    TempBufferRenderVertices[2].y = fwdY60 - sideX30;
    TempBufferRenderVertices[2].z = initialZ;
    TempBufferRenderVertices[2].u = 0.0f;
    TempBufferRenderVertices[2].v = 0.5f;
    TempBufferRenderVertices[2].r = r;
    TempBufferRenderVertices[2].g = g;
    TempBufferRenderVertices[2].b = b;
    TempBufferRenderVertices[2].a = 0xFF;

    TempBufferRenderVertices[3].x = fwdX60 - sideY30;
    TempBufferRenderVertices[3].y = fwdY60 + sideX30;
    TempBufferRenderVertices[3].z = initialZ;
    TempBufferRenderVertices[3].u = 1.0f;
    TempBufferRenderVertices[3].v = 0.5f;
    TempBufferRenderVertices[3].r = r;
    TempBufferRenderVertices[3].g = g;
    TempBufferRenderVertices[3].b = b;
    TempBufferRenderVertices[3].a = 0xFF;

    TempBufferIndicesStored = 6;
    TempBufferVerticesStored = 4;

    for (s32 i = 0; i < 20; i++) {
        s32 idx = TempBufferIndicesStored;
        u16 vtx = (u16)TempBufferVerticesStored;
        TempBufferRenderIndexList[idx + 0] = vtx;
        TempBufferRenderIndexList[idx + 1] = vtx - 1;
        TempBufferRenderIndexList[idx + 2] = vtx - 2;
        TempBufferRenderIndexList[idx + 3] = vtx;
        TempBufferRenderIndexList[idx + 4] = vtx + 1;
        TempBufferRenderIndexList[idx + 5] = vtx - 1;

        f32 fwdLen = (f32)(i * 72 + 60);
        f32 wave = GameSin((f32)((m_snTimeInMilliseconds + i * 900) & 0x7FF) * 0.0030679617f);
        f32 sideLen = (f32)((i * 970) / 20 + 30) + wave * 10.0f;
        if (zOff > 0.0f) {
            zOff -= 0.05f;
        }

        s32 v = TempBufferVerticesStored;
        TempBufferRenderVertices[v + 0].x = sunPos.x + fwdLen * dir.x + sideLen * dir.y;
        TempBufferRenderVertices[v + 0].y = sunPos.y + fwdLen * dir.y - sideLen * dir.x;
        TempBufferRenderVertices[v + 0].z = sunPos.z + zOff;
        TempBufferRenderVertices[v + 0].u = 0.0f;
        TempBufferRenderVertices[v + 0].v = 0.5f;
        TempBufferRenderVertices[v + 0].r = r;
        TempBufferRenderVertices[v + 0].g = g;
        TempBufferRenderVertices[v + 0].b = b;
        TempBufferRenderVertices[v + 0].a = 0xFF;

        TempBufferRenderVertices[v + 1].x = sunPos.x + fwdLen * dir.x - sideLen * dir.y;
        TempBufferRenderVertices[v + 1].y = sunPos.y + fwdLen * dir.y + sideLen * dir.x;
        TempBufferRenderVertices[v + 1].z = sunPos.z + zOff;
        TempBufferRenderVertices[v + 1].u = 1.0f;
        TempBufferRenderVertices[v + 1].v = 0.5f;
        TempBufferRenderVertices[v + 1].r = r;
        TempBufferRenderVertices[v + 1].g = g;
        TempBufferRenderVertices[v + 1].b = b;
        TempBufferRenderVertices[v + 1].a = 0xFF;

        TempBufferIndicesStored += 6;
        TempBufferVerticesStored += 2;
    }

    RwRenderStateSet(6, 0);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(0xB, 0);
    RwRenderStateSet(0xD, 1);
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(1, *(s32*)gpCoronaTexture[4]);

    if (RwIm3DTransform(TempBufferRenderVertices, TempBufferVerticesStored, 0, 1) != 0) {
        RwIm3DRenderIndexedPrimitive(3, TempBufferRenderIndexList, TempBufferIndicesStored);
        RwIm3DEnd();
    }

    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    RwRenderStateSet(0xB, 0);
    RwRenderStateSet(10, 0);
    TempBufferIndicesStored = 0;
    TempBufferVerticesStored = 0;
}

extern "C" void FUN_0027d488(void) {
    CCoronas::RenderSunReflection();
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027d488);
#endif
