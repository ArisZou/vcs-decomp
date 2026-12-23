#include "common.h"
#include "CPathFind.h"
#include "CCamera.h"
#include "CAutomobile.h"

static inline f32 sqrtf(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

extern "C" {
extern s32 CGame_currArea __asm__("D_00489F7C");
extern u32 m_FrameCounter __asm__("D_004CD124");
extern u8 D_00487498[];
extern u8 D_00478B30 __asm__("FUN_00478b30");
u8 GetCarPathLinkMaxWidth(CCarPathLink* link) __asm__("FUN_00266b70");
s32 GeneratePedCreationCoors(f32 minDist, f32 maxDist, f32 minDistOffScreen, f32 maxDistOffScreen, CPathFind* paths, CVectorPad* pos, s32 bLowSpawnRate, CVectorPad* outPos, u32* outNode1, u32* outNode2, f32* outPosBetween, void* camMatrix) __asm__("FUN_00268048");
void CalcPathSectorRect(f32 dist, CPathFind* paths, CVectorPad* pos, s32 unused, f32* outRect) __asm__("FUN_00268750");
s32 FindNodeClosestToCoors(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 ignoreSelected, s32 bWaterPath, s32 extra) __asm__("FUN_00268880");
s32 FindNthNodeClosestToCoors(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 n, s32 bWaterPath) __asm__("FUN_00268cf0");
s32 RecordNodesInCircle(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 maxNodes, CPathNode** outNodes, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 ignoreSelected, s32 bWaterPath) __asm__("FUN_00268e98");
s32 RecordNodesInSquare(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 maxNodes, u16* outNodeIds, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 ignoreSelected, s32 bWaterPath) __asm__("FUN_00269228");
s32 FindSegmentCircleIntersection(f32 radius, f32* p1, f32* p2, f32* center, f32* outT1, f32* outT2) __asm__("FUN_00267e98");
CVectorPad GetCarPathLinkCentrePosition(CCarPathLink* link) __asm__("FUN_00266bc0");
void GetCarPathLinkDirection(CCarPathLink* link, s8* outX, s8* outY) __asm__("FUN_00266cf0");
void DoPathSearch(f32 distLimit, CPathFind* paths, u8 type, CVectorPad* startPos, s32 startNodeId, CVectorPad* targetPos, CPathNode** outNodes, s16* pNumNodes, s16 maxNumNodes, void* vehicle, f32* pDist, s32 targetNodeId, s32 extra) __asm__("FUN_00266e80");
void FindNextNodeWandering(CPathFind* paths, u8 type, CVectorPad* pos, CPathNode** lastNode, CPathNode** nextNode, u8 curDir, u8* nextDir, s32 extra) __asm__("FUN_00267308");
s32 GenerateCarCreationCoors(f32 x, f32 y, f32 dirX, f32 dirY, f32 spawnDist, f32 angleLimit, CPathFind* paths, s32 forward, CVectorPad* outPos, u32* outNode1, u32* outNode2, f32* outPosBetween, s32 ignoreDisabled) __asm__("FUN_00267928");
s32 FindNodeClosestToCoorsFavourDirection(f32 dirX, f32 dirY, CPathFind* paths, CVectorPad* pos, u8 type) __asm__("FUN_00269600");
void FindNodePairClosestToCoors(f32 minDist, f32 maxDist, CPathFind* paths, CVectorPad* pos, u8 type, u32* outNode1, u32* outNode2, f32* outAngle, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 bWaterPath) __asm__("FUN_00269978");
f32 FindNodeOrientationForCarPlacement(CPathFind* paths, s32 nodeIdx) __asm__("FUN_0026a0d8");
void GetCarPathLinkNodes(CPathFind* paths, CCarPathLink* link, u16* outIdx, CPathLinkInfo* info) __asm__("FUN_0026a2b0");
void SwitchOffNodeAndNeighbours(CPathFind* paths, s32 nodeIdx, u32 disable) __asm__("FUN_0026ab80");
void SwitchRoadsInAngledArea(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, f32 width, CPathFind* paths, u8 type, u8 mode) __asm__("FUN_0026a6e0");
void MarkRoadsBetweenLevelsNodeAndNeighbours(CPathFind* paths, s32 nodeIdx) __asm__("FUN_0026ae20");
void MarkRoadsBetweenLevelsInArea(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, CPathFind* paths) __asm__("FUN_0026ac98");
bool TestForPedTrafficLight(CPathFind* paths, CPathNode* node1, CPathNode* node2) __asm__("FUN_0026af18");
s32 HasCarStoppedBecauseOfLight(CVehicle* veh) __asm__("FUN_0026af98");
bool TestCrossesRoad(CPathFind* paths, CPathNode* node1, CPathNode* node2) __asm__("FUN_0026b180");
CVectorPad FindNodeCoorsForScript(CPathFind* paths, s32 nodeIdx) __asm__("FUN_0026b200");
CVectorPad GetPathNodeCoorsForLane(CPathNode* node, u32 lane) __asm__("FUN_0026b428");
void AddPathNodeLaneOffset(CPathNode* node1, CPathNode* node2, u32 lane, f32* outX, f32* outY) __asm__("FUN_0026b510");
f32 GetCarPathLinkOneWayLaneOffset(CCarPathLink* link) __asm__("FUN_0026b5a8");
void CRect_Ctor(f32* rect) __asm__("FUN_002bf1a8");
s32 CPopulation_IsSkateable(CVectorPad* pos) __asm__("FUN_002b3ba0");
f32 GameCos(f32 x) __asm__("FUN_0044a0e0");
f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
s32 CWorld_GetIsLineOfSightClear(CVectorPad* p1, CVectorPad* p2, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 doSeeThroughCheck) __asm__("FUN_0018fc88");
f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_001967f8");
u32 GetRandomNumber(void) __asm__("FUN_00408058");
s32 CCamera_IsSphereVisible(f32 radius, void* cam, CVectorPad* pos, void* mat) __asm__("FUN_003816f8");
void FUN_00478aa8(u16* begin, u16* end, void* cmp);
void PathSearchState_Initialise(void* a, u32 startNode, u32 targetNode, u16* pathBuf, s32 maxNodes) __asm__("FUN_002615b0");
void FUN_00403798(void* a, void* buf, s32 size);
void FUN_0042db40(void* a);
void FUN_0011c9e0(void* a, void* b, void* c);
void FUN_0011ca80(void* a, void* b);
s32 FUN_0011cc78(void* a, void* b);
void FUN_0011cbd8(void* a, void* b);

#ifdef NON_MATCHING
u8 GetCarPathLinkMaxWidth(CCarPathLink* link) {
    CPathLinkInfo info;
    u16 nodeIds[8];
    GetCarPathLinkNodes(gThePaths, link, nodeIds, &info);
    u8 width1 = info.node1->m_width;
    u8 width2 = info.node2->m_width;
    return (width2 < width1) ? width1 : width2;
}
#else
u8 FUN_00266b70(CCarPathLink* link) {
    CPathLinkInfo info;
    u16 buf[8];
    GetCarPathLinkNodes(gThePaths, link, buf, &info);
    u8 w1 = info.node1->m_width;
    u8 w2 = info.node2->m_width;
    return (w2 < w1) ? w1 : w2;
}
#endif

#ifdef NON_MATCHING
CVectorPad GetCarPathLinkCentrePosition(CCarPathLink* link) {
    CPathLinkInfo info;
    u16 buf[8];
    GetCarPathLinkNodes(gThePaths, link, buf, &info);
    CVectorPad p1 = info.node1->GetPos();
    CVectorPad p2 = info.node2->GetPos();
    CVectorPad res;
    res.x = (p1.x + p2.x) * 0.5f;
    res.y = (p1.y + p2.y) * 0.5f;
    res.z = (p1.z + p2.z) * 0.5f;
    return res;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00266bc0);
#endif

#ifdef NON_MATCHING
void GetCarPathLinkDirection(CCarPathLink* link, s8* outX, s8* outY) {
    CPathLinkInfo info;
    u16 buf[8];
    GetCarPathLinkNodes(gThePaths, link, buf, &info);
    CVectorPad p2 = info.node2->GetPos();
    CVectorPad p1 = info.node1->GetPos();
    f32 dx = p1.x - p2.x;
    f32 dy = p1.y - p2.y;
    f32 len = sqrtf(dx * dx + dy * dy);
    if (len == 0.0f) {
        len = 1.0f;
    }
    *outX = (s8)(s32)((dx / len) * 100.0f);
    *outY = (s8)(s32)((dy / len) * 100.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00266cf0);
#endif

#ifdef NON_MATCHING
void DoPathSearch(f32 distLimit, CPathFind* paths, u8 type, CVectorPad* startPos, s32 startNodeId, CVectorPad* targetPos, CPathNode** outNodes, s16* pNumNodes, s16 maxNumNodes, void* vehicle, f32* pDist, s32 targetNodeId, s32 extra) {
    u8 buf[0x10000];
    struct {
        s32 pad0;
        s32 state;
        u16 pad8[4];
        u16 count;
        f32 distSq;
        u8 pad14[0xC];
    } searchState;
    u16 pathIds[304];
    u8 ctx1[0x40];
    u8 ctx2[0x40];
    CVectorPad tmpPos;

    if (targetNodeId < 0) {
        tmpPos = *targetPos;
        targetNodeId = FindNodeClosestToCoors(distLimit, paths, &tmpPos, type, extra, 0, 0, 0, 0);
    }
    if (targetNodeId < 0) {
        *pNumNodes = 0;
        if (pDist != NULL) {
            *pDist = 100000.0f;
        }
        return;
    }
    if (startNodeId < 0) {
        tmpPos = *startPos;
        startNodeId = FindNodeClosestToCoors(distLimit, paths, &tmpPos, type, extra, 0, 0, 0, 0);
        if (startNodeId < 0) {
            *pNumNodes = 0;
            if (pDist != NULL) {
                *pDist = 100000.0f;
            }
            return;
        }
    }
    if (startNodeId == targetNodeId) {
        *pNumNodes = 0;
        if (pDist != NULL) {
            *pDist = 0.0f;
        }
        return;
    }
    PathSearchState_Initialise(&searchState, targetNodeId & 0xFFFF, startNodeId & 0xFFFF, pathIds, 300);
    FUN_00403798(ctx2, buf, 0x1000);
    FUN_0042db40(&tmpPos);
    union {
        f32 f;
        u32 u;
    } packedY;
    packedY.f = tmpPos.y;
    packedY.u = (packedY.u & 0xFFFFFFFEu) | (u32)(extra & 1);
    tmpPos.y = packedY.f;
    FUN_0011c9e0(ctx1, ctx2, &tmpPos);
    FUN_0011ca80(ctx1, &searchState);
    while (FUN_0011cc78(ctx1, &searchState) == 0) {}
    if (searchState.state == 3 || searchState.state == 2) {
        *pNumNodes = 0;
        if (pDist != NULL) {
            *pDist = 100000.0f;
        }
        return;
    }
    FUN_0011cbd8(ctx1, &searchState);
    f32 fcount = (f32)(s32)(searchState.count - 1);
    f32 fmax = (f32)(s32)maxNumNodes;
    s32 n = (fmax < fcount) ? (s32)fmax : (s32)fcount;
    for (s32 i = 0; i < n; i++) {
        outNodes[i] = &paths->m_pathNodes[pathIds[i + 1]];
    }
    *pNumNodes = (s16)n;
    if (pDist != NULL) {
        *pDist = sqrtf(searchState.distSq);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00266e80);
#endif

#ifdef NON_MATCHING
void RemoveBadStartNode(CPathFind* paths, CVectorPad* pos, CPathNode** nodes, s16* pNumNodes) __asm__("FUN_00267208");
void RemoveBadStartNode(CPathFind* paths, CVectorPad* pos, CPathNode** nodes, s16* pNumNodes) {
    if (*pNumNodes > 1) {
        CVectorPad first;
        first.x = nodes[0]->GetX();
        first.y = nodes[0]->GetY();
        CVectorPad second;
        second.x = nodes[1]->GetX();
        second.y = nodes[1]->GetY();
        if ((first.x - pos->x) * (second.x - pos->x) +
            (first.y - pos->y) * (second.y - pos->y) < 0.0f) {
            (*pNumNodes)--;
            for (s16 i = 0; i < *pNumNodes; i++) {
                nodes[i] = nodes[i + 1];
            }
        }
    }
}
#else
void FUN_00267208(CPathFind* paths, CVectorPad* pos, CPathNode** nodes, s16* pNumNodes) {
    if (*pNumNodes > 1) {
        CVectorPad p0;
        p0.x = nodes[0]->GetX();
        p0.y = nodes[0]->GetY();
        CVectorPad p1;
        p1.x = nodes[1]->GetX();
        p1.y = nodes[1]->GetY();
        if ((p0.x - pos->x) * (p1.x - pos->x) +
            (p0.y - pos->y) * (p1.y - pos->y) < 0.0f) {
            (*pNumNodes)--;
            for (s16 i = 0; i < *pNumNodes; i++) {
                nodes[i] = nodes[i + 1];
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
void FindNextNodeWandering(CPathFind* paths, u8 type, CVectorPad* pos, CPathNode** lastNode, CPathNode** nextNode, u8 curDir, u8* nextDir, s32 extra) {
    CPathNode* cur = NULL;
    if (lastNode != NULL && *lastNode != NULL) {
        cur = *lastNode;
        f32 dx = pos->x - cur->GetX();
        f32 dy = pos->y - cur->GetY();
        f32 dz = pos->z - cur->GetZ();
        if (dx * dx + dy * dy + dz * dz <= 49.0f) {
            goto found;
        }
    }
    {
        CVectorPad p = *pos;
        s32 idx = FindNodeClosestToCoors(100.0f, paths, &p, type, 0, 0, 0, 0, extra);
        if (idx == -1) {
            *nextDir = 0;
            *nextNode = NULL;
            return;
        }
        cur = &paths->m_pathNodes[idx];
    }
found:
    f32 bestScore = -999999.0f;
    f32 dirX = GameSin((f32)curDir * 0.7853982f);
    f32 dirY = GameCos((f32)curDir * 0.7853982f);
    *nextNode = NULL;
    for (s32 i = 0; i < (s32)cur->NumLinks(); i++) {
        u16 nextIdx = paths->m_connections[cur->m_firstLink + i] & 0x3FFF;
        CPathNode* cand = &paths->m_pathNodes[nextIdx];
        if ((cur->m_flags & 0x20) == 0 && (cand->m_flags & 0x20) != 0) {
            continue;
        }
        CVectorPad p1 = *pos;
        p1.z += 1.0f;
        CVectorPad p2;
        p2.x = cand->GetX();
        p2.y = cand->GetY();
        p2.z = cand->GetZ() + 1.0f;
        if (CWorld_GetIsLineOfSightClear(&p1, &p2, 1, 0, 0, 0, 0, 0)) {
            if (extra != 0) {
                CVectorPad cp;
                cp.x = cand->GetX();
                cp.y = cand->GetY();
                cp.z = cand->GetZ();
                if (!CPopulation_IsSkateable(&cp)) {
                    continue;
                }
            }
            f32 dx = cand->GetX() - cur->GetX();
            f32 dy = cand->GetY() - cur->GetY();
            f32 len = sqrtf(dx * dx + dy * dy);
            dx /= len;
            dy /= len;
            f32 score = dx * dirX + dy * dirY;
            if (score >= bestScore) {
                *nextNode = cand;
                bestScore = score;
                u8 d;
                if (dx >= 0.0f) {
                    d = 2;
                    f32 ay = dy < 0.0f ? -dy : dy;
                    if (dx <= ay + ay) {
                        if (dx + dx < dy) {
                            *nextDir = 0;
                            continue;
                        }
                        d = 4;
                        if (dx * -2.0f <= dy) {
                            d = 1;
                            if (dy <= 0.0f) {
                                d = 3;
                            }
                        }
                    }
                } else {
                    f32 adx = -dx;
                    d = 6;
                    f32 ay = dy < 0.0f ? -dy : dy;
                    if (adx <= ay + ay) {
                        if (adx + adx < dy) {
                            *nextDir = 0;
                            continue;
                        }
                        d = 4;
                        if (dx + dx <= dy) {
                            d = 5;
                            if (dy > 0.0f) {
                                d = 7;
                            }
                        }
                    }
                }
                *nextDir = d;
            }
        }
    }
    if (*nextNode == NULL) {
        *nextDir = 0;
        *nextNode = cur;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00267308);
#endif

#ifdef NON_MATCHING
s32 GenerateCarCreationCoors(f32 x, f32 y, f32 dirX, f32 dirY, f32 spawnDist, f32 angleLimit, CPathFind* paths, s32 forward, CVectorPad* outPos, u32* outNode1, u32* outNode2, f32* outPosBetween, s32 ignoreDisabled) {
    if (paths->m_numCarPathNodes == 0) {
        return 0;
    }
    f32 maxDist = (spawnDist + 70.0f < spawnDist * 1.7f) ? spawnDist * 1.7f : spawnDist + 70.0f;
    if ((m_FrameCounter & 0x3F) == 0x3F) {
        CVectorPad p;
        p.x = x;
        p.y = y;
        p.z = 0.0f;
        s32 count = RecordNodesInSquare(310.0f, paths, &p, 0, 250, paths->m_carCreationNodes, ignoreDisabled, 0, 1, 0);
        paths->m_numCarCreationNodes = count;
        FUN_00478aa8(paths->m_carCreationNodes, &paths->m_carCreationNodes[count], &D_00478B30);
        paths->m_carCreationIdx = 0;
        return 0;
    }
    u32 total = paths->m_numCarCreationNodes;
    if (total == 0) {
        return 0;
    }
    u32 limit = total < 100 ? total : 100;
    for (u32 n = 0; n < limit; n++) {
        paths->m_carCreationIdx++;
        if ((u32)paths->m_carCreationIdx >= (u32)paths->m_numCarCreationNodes) {
            paths->m_carCreationIdx = 0;
        }
        u32 node1Idx = paths->m_carCreationNodes[paths->m_carCreationIdx];
        if (node1Idx != 0xFFFFFFFF) {
            CPathNode* node1 = &paths->m_pathNodes[node1Idx];
            if ((node1->m_flags & 0x20) != 0 && !ignoreDisabled) {
                continue;
            }
            f32 dx1 = node1->GetX() - x;
            f32 dy1 = node1->GetY() - y;
            f32 dist1Sq = dx1 * dx1 + dy1 * dy1;
            if (dist1Sq < maxDist * maxDist) {
                for (s32 i = 0; i < (s32)paths->m_pathNodes[node1Idx].NumLinks(); i++) {
                    u32 node2Idx = paths->m_connections[paths->m_pathNodes[node1Idx].m_firstLink + i] & 0x3FFF;
                    if (node1Idx == node2Idx) continue;
                    CPathNode* node2 = &paths->m_pathNodes[node2Idx];
                    if ((node2->m_flags & 0x20) != 0 && !ignoreDisabled) continue;
                    f32 dx2 = node2->GetX() - x;
                    f32 dy2 = node2->GetY() - y;
                    f32 dist2Sq = dx2 * dx2 + dy2 * dy2;
                    f32 reqDistSq = spawnDist * spawnDist;
                    if ((paths->m_pathNodes[node1Idx].m_flags & 0x100) != 0) {
                        reqDistSq *= 1.5f;
                    }
                    if ((dist1Sq - reqDistSq) * (dist2Sq - reqDistSq) < 0.0f) {
                        f32 d1 = sqrtf(dist1Sq);
                        f32 reqDist = spawnDist;
                        if ((paths->m_pathNodes[node1Idx].m_flags & 0x100) != 0) {
                            reqDist *= 1.5f;
                        }
                        f32 abs1 = d1 - reqDist;
                        if (abs1 < 0.0f) abs1 = -abs1;
                        f32 abs2 = sqrtf(dist2Sq) - reqDist;
                        if (abs2 < 0.0f) abs2 = -abs2;
                        f32 t = abs1 / (abs1 + abs2);
                        *outPosBetween = t;
                        f32 invT = 1.0f - t;
                        node1 = &paths->m_pathNodes[node1Idx];
                        node2 = &paths->m_pathNodes[node2Idx];
                        f32 z1 = node1->GetZ();
                        f32 z2 = node2->GetZ();
                        f32 px = invT * node1->GetX() + t * node2->GetX();
                        f32 py = invT * node1->GetY() + t * node2->GetY();
                        f32 vx = px - x;
                        f32 vy = py - y;
                        f32 vlen = sqrtf(vx * vx + vy * vy);
                        f32 dot = (vx / vlen) * dirX + (vy / vlen) * dirY;
                        if ((forward == 0 && dot <= angleLimit) || (forward != 0 && angleLimit < dot)) {
                            *outNode1 = node1Idx;
                            *outNode2 = node2Idx;
                            outPos->x = px;
                            outPos->y = py;
                            outPos->z = invT * z1 + t * z2;
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00267928);
#endif

static inline CVectorPad VecSub(const f32* a, const f32* b) {
    return CVectorPad(a[0] - b[0], a[1] - b[1], a[2] - b[2]);
}

#ifdef NON_MATCHING
s32 FindSegmentCircleIntersection(f32 radius, f32* p1, f32* p2, f32* center, f32* outT1, f32* outT2) {
    CVectorPad diff = VecSub(p2, p1);
    f32 len = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    if (len == 0.0f) {
        return 0;
    }
    f32 invLen = 1.0f / len;
    CVectorPad toCenter = VecSub(center, p1);
    diff.x *= invLen;
    diff.y *= invLen;
    diff.z *= invLen;
    f32 proj = diff.x * toCenter.x + diff.y * toCenter.y + diff.z * toCenter.z;
    if (proj < 0.0f) {
        return 0;
    }
    CVectorPad closest(p1[0] + proj * diff.x, p1[1] + proj * diff.y, p1[2] + proj * diff.z);
    f32 rx = center[0] - closest.x;
    f32 ry = center[1] - closest.y;
    f32 rz = center[2] - closest.z;
    f32 dist = sqrtf(rx * rx + ry * ry + rz * rz);
    f32 disc = radius * radius - dist * dist;
    if (disc >= 0.0f) {
        f32 half = sqrtf(disc);
        f32 t2 = proj + half;
        *outT1 = proj - half;
        *outT2 = t2;
        if (len < t2) {
            *outT2 = len;
        }
        if (*outT1 < 0.0f) {
            *outT1 = 0.0f;
        }
        *outT1 *= invLen;
        *outT2 *= invLen;
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00267e98);
#endif

#ifdef NON_MATCHING
s32 GeneratePedCreationCoors(f32 minDist, f32 maxDist, f32 minDistOffScreen, f32 maxDistOffScreen, CPathFind* paths, CVectorPad* pos, s32 bLowSpawnRate, CVectorPad* outPos, u32* outNode1, u32* outNode2, f32* outPosBetween, void* camMatrix) {
    f32 px = pos->x;
    f32 py = pos->y;
    if (paths->m_numPedPathNodes == 0) {
        return 0;
    }
    if ((m_FrameCounter & 0x3F) == 0x3F) {
        CVectorPad p;
        p.x = px;
        p.y = py;
        p.z = 0.0f;
        s32 count = RecordNodesInSquare(160.0f, paths, &p, 1, 240, paths->m_pedCreationNodes, 1, 0, 0, 0);
        paths->m_numPedCreationNodes = count;
        FUN_00478aa8(paths->m_pedCreationNodes, &paths->m_pedCreationNodes[count], &D_00478B30);
        paths->m_pedCreationIdx = 0;
        return 0;
    }
    u32 total = paths->m_numPedCreationNodes;
    if (total == 0) {
        return 0;
    }
    u32 limit = total < 150 ? total : 150;
    u32 randVal = GetRandomNumber() & 0xF;
    for (u32 n = 0; n < limit; n++) {
        paths->m_pedCreationIdx++;
        if ((u32)paths->m_pedCreationIdx >= (u32)paths->m_numPedCreationNodes) {
            paths->m_pedCreationIdx = 0;
        }
        u32 node1Idx = paths->m_pedCreationNodes[paths->m_pedCreationIdx];
        CPathNode* node1 = &paths->m_pathNodes[node1Idx];
        CVectorPad p1;
        p1.x = node1->GetX();
        p1.y = node1->GetY();
        p1.z = node1->GetZ();
        u32 numLinks = node1->NumLinks();
        for (u32 i = 0; i < numLinks; i++) {
            u16 conn = paths->m_connections[node1->m_firstLink + i];
            if ((s16)conn < 0) continue;
            if ((paths->m_pathNodes[node1Idx].m_flags & 0x20) != 0) continue;
            u32 node2Idx = conn & 0x3FFF;
            CPathNode* node2 = &paths->m_pathNodes[node2Idx];
            if ((node2->m_flags & 0x20) != 0) continue;
            CVectorPad p2;
            p2.x = node2->GetX();
            p2.y = node2->GetY();
            p2.z = node2->GetZ();
            f32 t1, t2;
            if (FindSegmentCircleIntersection(maxDist, (f32*)&p1, (f32*)&p2, (f32*)pos, &t1, &t2)) {
                u32 sr1 = D_00487498[(gThePaths->m_pathNodes[node1Idx].m_flags >> 12) & 3];
                u32 sr2 = D_00487498[(gThePaths->m_pathNodes[node2Idx].m_flags >> 12) & 3];
                u32 spawnRate = sr1 < sr2 ? sr2 : sr1;
                if (CGame_currArea == 4) {
                    spawnRate = 9;
                } else if (bLowSpawnRate != 0) {
                    spawnRate = 12;
                }
                if ((s32)randVal <= (s32)spawnRate) {
                    for (s32 attempt = 0; attempt < 15; attempt++) {
                        u8 r = GetRandomNumber();
                        f32 t = (f32)r * (t2 - t1) * 0.00390625f + t1;
                        *outPosBetween = t;
                        f32 invT = 1.0f - t;
                        CVectorPad cand;
                        cand.x = invT * p1.x + t * p2.x;
                        cand.y = invT * p1.y + t * p2.y;
                        cand.z = invT * p1.z + t * p2.z;
                        f32 dx = cand.x - px;
                        f32 dy = cand.y - py;
                        f32 dist = sqrtf(dx * dx + dy * dy);
                        s32 visible;
                        if (camMatrix != NULL) {
                            visible = CCamera_IsSphereVisible(2.0f, &TheCamera, &cand, camMatrix);
                        } else {
                            visible = CCamera_IsSphereVisible(2.0f, &TheCamera, &cand, &TheCamera.m_cameraMatrix);
                        }
                        f32 lo = visible ? minDist : minDistOffScreen;
                        f32 hi = visible ? maxDist : maxDistOffScreen;
                        if (lo < dist && dist < hi) {
                            *outNode1 = node1Idx;
                            *outNode2 = node2Idx;
                            *outPos = cand;
                            s32 found = 0;
                            f32 gz = CWorld_FindGroundZFor3DCoord(cand.x, cand.y, cand.z + 2.0f, &found);
                            if (found) {
                                f32 dz = gz - cand.z;
                                if (dz < 0.0f) dz = -dz;
                                if (dz > 3.0f) {
                                    return 0;
                                }
                                outPos->z = gz;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00268048);
#endif

#ifdef NON_MATCHING
void CalcPathSectorRect(f32 dist, CPathFind* paths, CVectorPad* pos, s32 unused, f32* outRect) {
    s32 x1 = (s32)((pos->x - dist) * 0.0125f + 30.0f);
    s32 x2 = (s32)((pos->x + dist) * 0.0125f + 30.0f);
    s32 y1 = (s32)((pos->y - dist) * 0.0125f + 25.0f);
    s32 y2 = (s32)((pos->y + dist) * 0.0125f + 25.0f);
    x1 = (x1 > 0x31) ? 0x31 : x1;
    x2 = (x2 > 0x31) ? 0x31 : x2;
    y1 = (y1 > 0x31) ? 0x31 : y1;
    y2 = (y2 > 0x31) ? 0x31 : y2;
    y1 = (y1 < 0) ? 0 : y1;
    x2 = (x2 < 0) ? 0 : x2;
    x1 = (x1 < 0) ? 0 : x1;
    y2 = (y2 < 0) ? 0 : y2;
    if (x1 <= 0) x1 = 0;
    if (y2 >= 0x31) y2 = 0x31;
    if (y1 <= 0) y1 = 0;
    if (x2 >= 0x31) x2 = 0x31;
    outRect[0] = (f32)x1;
    outRect[3] = (f32)y1;
    outRect[2] = (f32)x2;
    outRect[1] = (f32)y2;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00268750);
#endif

#ifdef NON_MATCHING
s32 FindNodeClosestToCoors(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 ignoreSelected, s32 bWaterPath, s32 extra) {
    f32 bestDist = distLimit * distLimit;
    s32 bestNode = -1;
    f32 rect[4];
    if (distLimit > 100.0f) {
        CVectorPad p = *pos;
        bestNode = FindNodeClosestToCoors(100.0f, paths, &p, type, ignoreDisabled, ignoreBetweenLevels, ignoreSelected, bWaterPath, extra);
        if (bestNode != -1) {
            return bestNode;
        }
    }
    CRect_Ctor(rect);
    CVectorPad p = *pos;
    CalcPathSectorRect(distLimit, paths, &p, type, rect);
    for (s32 y = (s32)rect[3]; (f32)y <= rect[1]; y++) {
        for (s32 x = (s32)rect[0]; (f32)x <= rect[2]; x++) {
            CPathSector* sec = &paths->m_sectors[x][y];
            if (sec->lists[type] != NULL && sec->counts[type] != 0) {
                for (s32 i = 0; i < (s32)sec->counts[type]; i++) {
                    u32 nodeIdx = sec->lists[type][i];
                    u16 flags = paths->m_pathNodes[nodeIdx].m_flags;
                    if (!ignoreDisabled && (flags & 0x20) != 0) continue;
                    if (ignoreBetweenLevels && (flags & 0x40) != 0) continue;
                    if (!ignoreSelected && (flags & 0x200) != 0) continue;
                    if ((bWaterPath == 0 && (flags & 0x100) == 0) ||
                        (bWaterPath == 1 && (flags & 0x100) != 0) ||
                        bWaterPath == 2) {
                        CPathNode* node = &paths->m_pathNodes[nodeIdx];
                        CVectorPad diff;
                        diff.x = node->GetX() - pos->x;
                        diff.y = node->GetY() - pos->y;
                        diff.z = node->GetZ() - pos->z;
                        f32 d = (diff.x < 0.0f ? -diff.x : diff.x) +
                                (diff.y < 0.0f ? -diff.y : diff.y) +
                                (diff.z < 0.0f ? -diff.z : diff.z) * 3.0f;
                        if (extra == 0 || CPopulation_IsSkateable(&diff)) {
                            if (d < bestDist) {
                                if (d < 0.010000001f) {
                                    return nodeIdx;
                                }
                                bestDist = d;
                                bestNode = nodeIdx;
                            }
                        }
                    }
                }
            }
        }
    }
    return bestNode;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00268880);
#endif

#ifdef NON_MATCHING
s32 FindNthNodeClosestToCoors(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 n, s32 bWaterPath) {
    s32 start = 0;
    s32 end = 0;
    if (type == 0) {
        start = 0;
        end = paths->m_numCarPathNodes;
    } else if (type == 1) {
        start = paths->m_numCarPathNodes;
        end = paths->m_numPathNodes;
    }
    for (s32 i = start; i < end; i++) {
        paths->m_pathNodes[i].m_flags &= 0xFDFF;
    }
    while (n >= 1) {
        CVectorPad p = *pos;
        s32 node = FindNodeClosestToCoors(distLimit, paths, &p, type, ignoreDisabled, ignoreBetweenLevels, 1, bWaterPath, 0);
        if (node < 0) {
            return -1;
        }
        n--;
        paths->m_pathNodes[node].m_flags |= 0x200;
    }
    CVectorPad p = *pos;
    return FindNodeClosestToCoors(distLimit, paths, &p, type, ignoreDisabled, ignoreBetweenLevels, 1, bWaterPath, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00268cf0);
#endif

#ifdef NON_MATCHING
s32 RecordNodesInCircle(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 maxNodes, CPathNode** outNodes, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 ignoreSelected, s32 bWaterPath) {
    f32 maxDistSq = distLimit * distLimit;
    f32 rect[4];
    CRect_Ctor(rect);
    CVectorPad p = *pos;
    CalcPathSectorRect(distLimit, paths, &p, type, rect);
    s32 count = 0;
    for (s32 y = (s32)rect[3]; (f32)y <= rect[1]; y++) {
        for (s32 x = (s32)rect[0]; (f32)x <= rect[2]; x++) {
            CPathSector* sec = &paths->m_sectors[x][y];
            if (sec->lists[type] != NULL && sec->counts[type] != 0) {
                for (s32 i = 0; i < (s32)sec->counts[type]; i++) {
                    u32 nodeIdx = sec->lists[type][i];
                    u16 flags = paths->m_pathNodes[nodeIdx].m_flags;
                    if (!ignoreDisabled && (flags & 0x20) != 0) continue;
                    if (ignoreBetweenLevels && (flags & 0x40) != 0) continue;
                    if (ignoreSelected && (flags & 0x200) != 0) continue;
                    if ((bWaterPath == 0 && (flags & 0x100) == 0) ||
                        (bWaterPath == 1 && (flags & 0x100) != 0) ||
                        bWaterPath == 2) {
                        CPathNode* node = &paths->m_pathNodes[nodeIdx];
                        f32 dx = pos->x - node->GetX();
                        f32 dy = pos->y - node->GetY();
                        f32 dz = pos->z - node->GetZ();
                        if (dx * dx + dy * dy + dz * dz < maxDistSq) {
                            outNodes[count++] = node;
                        }
                        if (count == maxNodes) {
                            return count;
                        }
                    }
                }
            }
        }
    }
    return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00268e98);
#endif

#ifdef NON_MATCHING
s32 RecordNodesInSquare(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 maxNodes, u16* outNodeIds, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 ignoreSelected, s32 bWaterPath) {
    f32 rect[4];
    CRect_Ctor(rect);
    CVectorPad p = *pos;
    CalcPathSectorRect(distLimit, paths, &p, type, rect);
    s32 count = 0;
    for (s32 y = (s32)rect[3]; (f32)y <= rect[1]; y++) {
        for (s32 x = (s32)rect[0]; (f32)x <= rect[2]; x++) {
            CPathSector* sec = &paths->m_sectors[x][y];
            if (sec->lists[type] != NULL && sec->counts[type] != 0) {
                for (s32 i = 0; i < (s32)sec->counts[type]; i++) {
                    u16 nodeId = sec->lists[type][i];
                    u16 flags = paths->m_pathNodes[nodeId].m_flags;
                    if (!ignoreDisabled && (flags & 0x20) != 0) continue;
                    if (ignoreBetweenLevels && (flags & 0x40) != 0) continue;
                    if (ignoreSelected && (flags & 0x200) != 0) continue;
                    if ((bWaterPath == 0 && (flags & 0x100) == 0) ||
                        (bWaterPath == 1 && (flags & 0x100) != 0) ||
                        bWaterPath == 2) {
                        CPathNode* node = &paths->m_pathNodes[nodeId];
                        f32 nz = node->GetZ();
                        if ((CGame_currArea == 4 && nz < -50.0f) || nz > -50.0f) {
                            f32 dx = pos->x - node->GetX();
                            f32 dy = pos->y - node->GetY();
                            if (dx < 0.0f) dx = -dx;
                            if (dy < 0.0f) dy = -dy;
                            if (dx < distLimit && dy < distLimit) {
                                outNodeIds[count++] = nodeId;
                            }
                            if (count == maxNodes) {
                                return count;
                            }
                        }
                    }
                }
            }
        }
    }
    return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00269228);
#endif

#ifdef NON_MATCHING
s32 FindNodeClosestToCoorsFavourDirection(f32 dirX, f32 dirY, CPathFind* paths, CVectorPad* pos, u8 type) {
    f32 rect[4];
    CRect_Ctor(rect);
    f32 bestScore = 10000.0f;
    f32 distLimit = 100.0f;
    s32 bestNode = -1;
    for (s32 attempt = 0; attempt < 2; attempt++) {
        bestNode = -1;
        CVectorPad p = *pos;
        CalcPathSectorRect(distLimit, paths, &p, type, rect);
        for (s32 y = (s32)rect[3]; (f32)y <= rect[1]; y++) {
            for (s32 x = (s32)rect[0]; (f32)x <= rect[2]; x++) {
                CPathSector* sec = &paths->m_sectors[x][y];
                if (sec->lists[type] != NULL && sec->counts[type] != 0) {
                    for (s32 i = 0; i < (s32)sec->counts[type]; i++) {
                        u16 nodeId = sec->lists[type][i];
                        CPathNode* node = &paths->m_pathNodes[nodeId];
                        f32 dx = node->GetX() - pos->x;
                        f32 dy = node->GetY() - pos->y;
                        f32 dz = node->GetZ() - pos->z;
                        f32 d = (dx < 0.0f ? -dx : dx) +
                                (dy < 0.0f ? -dy : dy) +
                                (dz < 0.0f ? -dz : dz) * 3.0f;
                        if (d < bestScore) {
                            f32 len = sqrtf(dx * dx + dy * dy);
                            f32 nx, ny;
                            if (len == 0.0f) {
                                nx = dirX * 1.0f;
                                ny = dy;
                            } else {
                                ny = dy / len;
                                nx = (dx / len) * dirX;
                            }
                            f32 score = d + ((nx + ny * dirY) - 1.0f) * -20.0f;
                            if (score < bestScore) {
                                bestScore = score;
                                bestNode = nodeId;
                            }
                        }
                    }
                }
            }
        }
        if (bestNode != -1) break;
        distLimit = 99999.0f;
    }
    return bestNode;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00269600);
#endif

#ifdef NON_MATCHING
void FindNodePairClosestToCoors(f32 minDist, f32 maxDist, CPathFind* paths, CVectorPad* pos, u8 type, u32* outNode1, u32* outNode2, f32* outAngle, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 bWaterPath) {
    f32 rect[4];
    CRect_Ctor(rect);
    f32 bestDist = 1e8f;
    u32 bestNode1 = 0;
    u32 bestNode2 = 0;
    CVectorPad p = *pos;
    CalcPathSectorRect(maxDist, paths, &p, type, rect);
    for (s32 y = (s32)rect[3]; (f32)y <= rect[1]; y++) {
        for (s32 x = (s32)rect[0]; (f32)x <= rect[2]; x++) {
            CPathSector* sec = &paths->m_sectors[x][y];
            if (sec->lists[type] != NULL && sec->counts[type] != 0) {
                for (s32 i = 0; i < (s32)sec->counts[type]; i++) {
                    u32 node1Idx = sec->lists[type][i];
                    CPathNode* node1 = &paths->m_pathNodes[node1Idx];
                    if (!ignoreDisabled && (node1->m_flags & 0x20) != 0) continue;
                    if (ignoreBetweenLevels && (node1->m_flags & 0x40) != 0) continue;
                    if ((bWaterPath == 0 && (node1->m_flags & 0x100) == 0) ||
                        (bWaterPath == 1 && (node1->m_flags & 0x100) != 0) ||
                        bWaterPath == 2) {
                        f32 dx = node1->GetX() - pos->x;
                        f32 dy = node1->GetY() - pos->y;
                        f32 dz = node1->GetZ() - pos->z;
                        f32 d = (dx < 0.0f ? -dx : dx) +
                                (dy < 0.0f ? -dy : dy) +
                                (dz < 0.0f ? -dz : dz) * 3.0f;
                        if (d < bestDist) {
                            for (s32 j = 0; j < (s32)node1->NumLinks(); j++) {
                                u32 node2Idx = paths->m_connections[node1->m_firstLink + j] & 0x3FFF;
                                CPathNode* node2 = &paths->m_pathNodes[node2Idx];
                                if (!ignoreDisabled && (node2->m_flags & 0x20) != 0) continue;
                                if (ignoreBetweenLevels && (node2->m_flags & 0x40) != 0) continue;
                                f32 ldx = node1->GetX() - node2->GetX();
                                f32 ldy = node1->GetY() - node2->GetY();
                                f32 ldz = node1->GetZ() - node2->GetZ();
                                if (minDist < sqrtf(ldx * ldx + ldy * ldy + ldz * ldz)) {
                                    bestDist = d;
                                    bestNode1 = node1Idx;
                                    bestNode2 = node2Idx;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (bestDist >= maxDist * maxDist) {
        *outNode1 = 0xFFFFFFFF;
        *outNode2 = 0xFFFFFFFF;
        *outAngle = 0.0f;
    } else {
        *outNode1 = bestNode1;
        *outNode2 = bestNode2;
        CPathNode* n1 = &paths->m_pathNodes[bestNode1];
        CPathNode* n2 = &paths->m_pathNodes[bestNode2];
        f32 dx = n1->GetX() - n2->GetX();
        f32 dy = n1->GetY() - n2->GetY();
        f32 lenSq = dx * dx + dy * dy;
        f32 nx = 1.0f;
        if (lenSq > 0.0f) {
            f32 inv = 1.0f / sqrtf(lenSq);
            nx = dx * inv;
            dy *= inv;
        }
        f32 angle = 0.0f;
        if (-nx != 0.0f || dy != 0.0f) {
            angle = CVectorAtan2(-nx, dy);
        }
        *outAngle = angle * 57.295776f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_00269978);
#endif

#ifdef NON_MATCHING
f32 FindNodeOrientationForCarPlacement(CPathFind* paths, s32 nodeIdx) {
    CPathNode* node = &paths->m_pathNodes[nodeIdx];
    if (node->NumLinks() == 0) {
        return 0.0f;
    }
    CPathNode* next = &paths->m_pathNodes[paths->m_connections[node->m_firstLink] & 0x3FFF];
    CVectorPad p1 = next->GetPos();
    CVectorPad p2 = node->GetPos();
    f32 dx = p1.x - p2.x;
    f32 dy = p1.y - p2.y;
    f32 lenSq = dx * dx + dy * dy;
    f32 nx = 1.0f;
    if (lenSq > 0.0f) {
        f32 inv = 1.0f / sqrtf(lenSq);
        dy *= inv;
        nx = dx * inv;
    }
    f32 angle = 0.0f;
    if (-nx != 0.0f || dy != 0.0f) {
        angle = CVectorAtan2(-nx, dy);
    }
    return angle * 57.295776f;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026a0d8);
#endif

#ifdef NON_MATCHING
void GetCarPathLinkNodes(CPathFind* paths, CCarPathLink* link, u16* outIdx, CPathLinkInfo* info) {
    info->link = link;
    info->linkIdx = (u16)(link - paths->m_carPathLinks);
    info->node1Idx = link->m_attachedToNode & 0x3FFF;
    CPathNode* node1 = &paths->m_pathNodes[info->node1Idx];
    info->node1 = node1;
    *outIdx = 0;
    while (*outIdx < node1->NumLinks()) {
        s32 idx = node1->m_firstLink + *outIdx;
        if (paths->m_carPathConnections[idx] == info->linkIdx) {
            info->node2Idx = paths->m_connections[idx] & 0x3FFF;
            info->node2 = &paths->m_pathNodes[info->node2Idx];
            return;
        }
        (*outIdx)++;
    }
    info->node2 = NULL;
    info->node2Idx = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026a2b0);
#endif

#ifdef NON_MATCHING
void SwitchCarRoadsInArea(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, CPathFind* paths, u32 disable) __asm__("FUN_0026a388");
void SwitchCarRoadsInArea(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, CPathFind* paths, u32 disable) {
    for (s32 i = 0; i < paths->m_numCarPathNodes; i++) {
        CPathNode& node = paths->m_pathNodes[i];
        CVectorPad pos;
        pos.x = node.GetX();
        pos.y = node.GetY();
        pos.z = node.GetZ();
        if (x1 <= pos.x && pos.x <= x2 && y1 <= pos.y && pos.y <= y2 && z1 <= pos.z && pos.z <= z2) {
            if (((node.m_flags >> 5) & 1) != (disable & 0xFFFF)) {
                SwitchOffNodeAndNeighbours(paths, i, disable);
            }
        }
    }
}
#else
void FUN_0026a388(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, CPathFind* paths, u32 disable) {
    for (s32 i = 0; i < paths->m_numCarPathNodes; i++) {
        CVectorPad pos;
        pos.x = paths->m_pathNodes[i].GetX();
        pos.y = paths->m_pathNodes[i].GetY();
        pos.z = paths->m_pathNodes[i].GetZ();
        if (x1 <= pos.x && pos.x <= x2 && y1 <= pos.y && pos.y <= y2 && z1 <= pos.z && pos.z <= z2) {
            if (((paths->m_pathNodes[i].m_flags >> 5) & 1) != (disable & 0xFFFF)) {
                SwitchOffNodeAndNeighbours(paths, i, disable);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
void SwitchPedRoadsOffInArea(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, CPathFind* paths, u32 disable) __asm__("FUN_0026a530");
void SwitchPedRoadsOffInArea(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, CPathFind* paths, u32 disable) {
    for (s32 i = paths->m_numCarPathNodes; i < paths->m_numPathNodes; i++) {
        CPathNode& node = paths->m_pathNodes[i];
        CVectorPad pos;
        pos.x = node.GetX();
        pos.y = node.GetY();
        pos.z = node.GetZ();
        if (x1 <= pos.x && pos.x <= x2 && y1 <= pos.y && pos.y <= y2 && z1 <= pos.z && pos.z <= z2) {
            if (((node.m_flags >> 5) & 1) != (disable & 0xFFFF)) {
                SwitchOffNodeAndNeighbours(paths, i, disable);
            }
        }
    }
}
#else
void FUN_0026a530(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, CPathFind* paths, u32 disable) {
    for (s32 i = paths->m_numCarPathNodes; i < paths->m_numPathNodes; i++) {
        CVectorPad pos;
        pos.x = paths->m_pathNodes[i].GetX();
        pos.y = paths->m_pathNodes[i].GetY();
        pos.z = paths->m_pathNodes[i].GetZ();
        if (x1 <= pos.x && pos.x <= x2 && y1 <= pos.y && pos.y <= y2 && z1 <= pos.z && pos.z <= z2) {
            if (((paths->m_pathNodes[i].m_flags >> 5) & 1) != (disable & 0xFFFF)) {
                SwitchOffNodeAndNeighbours(paths, i, disable);
            }
        }
    }
}
#endif

__asm__(".balign 8\n");

#ifdef NON_MATCHING
void SwitchRoadsInAngledArea(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, f32 width, CPathFind* paths, u8 type, u8 mode) {
    s32 start, end;
    if (type == 0) {
        start = paths->m_numCarPathNodes;
        end = paths->m_numPathNodes;
    } else {
        start = 0;
        end = paths->m_numCarPathNodes;
    }
    if (z2 < z1) {
        f32 tmp = z2;
        z2 = z1;
        z1 = tmp;
    }
    f32 dx = x2 - x1;
    f32 dy = y2 - y1;
    f32 angle = CVectorAtan2(dx, y1 - y2) + 1.5707964f;
    while (angle < 0.0f) angle += 6.2831855f;
    while (angle > 6.2831855f) angle -= 6.2831855f;
    f32 wx = (width * GameSin(angle) + x1) - x1;
    f32 wy = (width * -GameCos(angle) + y1) - y1;
    f32 lenSq = dx * dx + dy * dy;
    f32 len = sqrtf(lenSq);
    f32 ux = 1.0f;
    f32 uy = dy;
    if (lenSq > 0.0f) {
        f32 inv = 1.0f / len;
        uy = dy * inv;
        ux = dx * inv;
    }
    f32 wSq = wx * wx + wy * wy;
    f32 wux = 1.0f;
    f32 wuy = wy;
    if (wSq > 0.0f) {
        f32 inv = 1.0f / sqrtf(wSq);
        wuy = wy * inv;
        wux = wx * inv;
    }
    for (s32 i = start; i < end; i++) {
        CPathNode* node = &paths->m_pathNodes[i];
        f32 nz = node->GetZ();
        if (z1 <= nz && nz <= z2) {
            f32 px = node->GetX() - x1;
            f32 py = node->GetY() - y1;
            f32 proj1 = px * ux + py * uy;
            if (0.0f <= proj1 && proj1 <= len) {
                f32 proj2 = px * wux + py * wuy;
                if (0.0f <= proj2 && proj2 <= width) {
                    if (((node->m_flags >> 5) & 1) != (mode == 0)) {
                        SwitchOffNodeAndNeighbours(paths, i, mode != 0 ? 1 : 0);
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026a6e0);
#endif

#ifdef NON_MATCHING
void SwitchOffNodeAndNeighbours(CPathFind* paths, s32 nodeIdx, u32 disable) {
    paths->m_pathNodes[nodeIdx].m_flags = (paths->m_pathNodes[nodeIdx].m_flags & 0xFFDF) | (u16)((disable & 1) << 5);
    if (paths->m_pathNodes[nodeIdx].NumLinks() < 3) {
        for (s32 i = 0; i < (s32)paths->m_pathNodes[nodeIdx].NumLinks(); i++) {
            u32 nextIdx = paths->m_connections[paths->m_pathNodes[nodeIdx].m_firstLink + i] & 0x3FFF;
            u16 flags = paths->m_pathNodes[nextIdx].m_flags;
            if (((flags >> 5) & 1) != (disable & 0xFFFF) && (flags & 0xF) < 3) {
                SwitchOffNodeAndNeighbours(paths, nextIdx, disable);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026ab80);
#endif

#ifdef NON_MATCHING
void MarkRoadsBetweenLevelsInArea(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, CPathFind* paths) {
    for (s32 i = 0; i < paths->m_numCarPathNodes; i++) {
        CVectorPad pos;
        pos.x = paths->m_pathNodes[i].GetX();
        pos.y = paths->m_pathNodes[i].GetY();
        pos.z = paths->m_pathNodes[i].GetZ();
        if (x1 <= pos.x && pos.x <= x2 && y1 <= pos.y && pos.y <= y2 && z1 <= pos.z && pos.z <= z2) {
            if ((paths->m_pathNodes[i].m_flags & 0x40) == 0) {
                MarkRoadsBetweenLevelsNodeAndNeighbours(paths, i);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026ac98);
#endif

#ifdef NON_MATCHING
void MarkRoadsBetweenLevelsNodeAndNeighbours(CPathFind* paths, s32 nodeIdx) {
    paths->m_pathNodes[nodeIdx].m_flags |= 0x40;
    if (paths->m_pathNodes[nodeIdx].NumLinks() < 3) {
        for (s32 i = 0; i < (s32)paths->m_pathNodes[nodeIdx].NumLinks(); i++) {
            u32 nextIdx = paths->m_connections[paths->m_pathNodes[nodeIdx].m_firstLink + i] & 0x3FFF;
            u16 flags = paths->m_pathNodes[nextIdx].m_flags;
            if ((flags & 0x40) == 0 && (flags & 0xF) < 3) {
                MarkRoadsBetweenLevelsNodeAndNeighbours(paths, nextIdx);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026ae20);
#endif

#ifdef NON_MATCHING
bool TestForPedTrafficLight(CPathFind* paths, CPathNode* node1, CPathNode* node2) {
    s32 numLinks = node1->NumLinks();
    if (numLinks == 0) {
        return false;
    }
    u16* conns = &paths->m_connections[node1->m_firstLink];
    for (s16 i = 0; i < numLinks; i++) {
        u16 c = *conns;
        if (&paths->m_pathNodes[c & 0x3FFF] == node2) {
            return (c >> 14) & 1;
        }
        conns++;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026af18);
#endif

#ifdef NON_MATCHING
s32 HasCarStoppedBecauseOfLight(CVehicle* veh) {
    u32 status = veh->m_nEntityStatus;
    if (status != STATUS_SIMPLE && status != STATUS_PHYSICS) {
        return 0;
    }
    s16 curNode = veh->AutoPilot.m_aPathNodeInfo[1].m_nAttachedNode;
    if (curNode == 0) {
        return 0;
    }
    s16 nextNode = veh->AutoPilot.m_aPathNodeInfo[2].m_nAttachedNode;
    if (nextNode != 0) {
        s16 i = 0;
        u32 numLinks = gThePaths->m_pathNodes[curNode].NumLinks();
        if (numLinks != 0) {
            u16* conns = &gThePaths->m_connections[gThePaths->m_pathNodes[curNode].m_firstLink];
            for (; i < (s32)numLinks; i++) {
                if ((*conns & 0x3FFF) == nextNode) {
                    break;
                }
                conns++;
            }
        }
        if (i < (s32)gThePaths->m_pathNodes[curNode].NumLinks()) {
            s16 linkIdx = gThePaths->m_carPathConnections[gThePaths->m_pathNodes[curNode].m_firstLink + i];
            if ((gThePaths->m_carPathLinks[linkIdx].m_attachedToNode & 0xC000) != 0) {
                return 1;
            }
        }
    }
    s16 prevNode = veh->AutoPilot.m_aPathNodeInfo[0].m_nAttachedNode;
    if (prevNode != 0) {
        s16 i = 0;
        u32 numLinks = gThePaths->m_pathNodes[curNode].NumLinks();
        if (numLinks != 0) {
            u16* conns = &gThePaths->m_connections[gThePaths->m_pathNodes[curNode].m_firstLink];
            for (; i < (s32)numLinks; i++) {
                if ((*conns & 0x3FFF) == prevNode) {
                    break;
                }
                conns++;
            }
        }
        if (i < (s32)gThePaths->m_pathNodes[curNode].NumLinks()) {
            s16 linkIdx = gThePaths->m_carPathConnections[gThePaths->m_pathNodes[curNode].m_firstLink + i];
            if ((gThePaths->m_carPathLinks[linkIdx].m_attachedToNode & 0xC000) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026af98);
#endif

#ifdef NON_MATCHING
bool TestCrossesRoad(CPathFind* paths, CPathNode* node1, CPathNode* node2) {
    s32 numLinks = node1->NumLinks();
    if (numLinks == 0) {
        return false;
    }
    u16* conns = &paths->m_connections[node1->m_firstLink];
    for (s16 i = 0; i < numLinks; i++) {
        u16 c = *conns;
        if (&paths->m_pathNodes[c & 0x3FFF] == node2) {
            return (c >> 15) & 1;
        }
        conns++;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026b180);
#endif

#ifdef NON_MATCHING
CVectorPad FindNodeCoorsForScript(CPathFind* paths, s32 nodeIdx) {
    CVectorPad res;
    if (nodeIdx < 0 || nodeIdx > paths->m_numPathNodes) {
        res.x = 0.0f;
        res.y = 0.0f;
        res.z = 0.0f;
        return res;
    }
    CPathNode* node = &paths->m_pathNodes[nodeIdx];
    CVectorPad pos = node->GetPos();
    if (node->m_width != 0 && node->NumLinks() != 0) {
        CPathNode* next = &paths->m_pathNodes[paths->m_connections[node->m_firstLink] & 0x3FFF];
        CVectorPad nextPos = next->GetPos();
        f32 dx = nextPos.x - pos.x;
        f32 dy = nextPos.y - pos.y;
        f32 lenSq = dx * dx + dy * dy;
        f32 nx = 1.0f;
        if (lenSq > 0.0f) {
            f32 inv = 1.0f / sqrtf(lenSq);
            dy *= inv;
            nx = dx * inv;
        }
        if (nx < 0.0f) {
            nx = -nx;
            dy = -dy;
        }
        u8 w = paths->m_pathNodes[nodeIdx].m_width;
        f32 offset = (f32)w * 0.0625f + 2.5f;
        res.z = pos.z;
        res.y = pos.y + offset * nx;
        res.x = pos.x + offset * -dy;
        return res;
    }
    res.x = pos.x;
    res.y = pos.y;
    res.z = pos.z;
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026b200);
#endif

#ifdef NON_MATCHING
CVectorPad GetPathNodeCoorsForLane(CPathNode* node, u32 lane) {
    lane &= 0xFFFF;
    f32 x = node->GetX();
    f32 y = node->GetY();
    f32 z = node->GetZ();
    u8 width = node->m_width;
    s32 laneY = ((lane >> 4) & 0xF) - 7;
    s32 laneX = (lane & 0xF) - 7;
    CVectorPad res;
    res.x = x + (f32)(laneX * width) * 0.00775f;
    res.y = y + (f32)(laneY * width) * 0.00775f;
    res.z = z;
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026b428);
#endif

#ifdef NON_MATCHING
void AddPathNodeLaneOffset(CPathNode* node1, CPathNode* node2, u32 lane, f32* outX, f32* outY) {
    lane &= 0xFFFF;
    u8 widthX = (node1->m_width < node2->m_width) ? node1->m_width : node2->m_width;
    *outX += (f32)(((lane & 0xF) - 7) * widthX) * 0.00775f;
    u8 widthY = (node1->m_width < node2->m_width) ? node1->m_width : node2->m_width;
    *outY += (f32)(((lane >> 4 & 0xF) - 7) * widthY) * 0.00775f;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026b510);
#endif

#ifdef NON_MATCHING
f32 GetCarPathLinkOneWayLaneOffset(CCarPathLink* link) {
    u16 flags = link->m_flags;
    u16 laneCount;
    if ((flags & 7) == 0) {
        laneCount = flags >> 3;
    } else if ((flags & 0x38) != 0) {
        return (f32)GetCarPathLinkMaxWidth(link) * 0.0125f + 0.5f;
    } else {
        laneCount = link->m_lowFlags;
    }
    return 0.5f - (f32)(laneCount & 7) * 0.5f;
}
#else
INCLUDE_ASM("asm/nonmatchings/pathfind", FUN_0026b5a8);
#endif

} /* extern "C" */

INCLUDE_ASM("asm/nonmatchings/pathfind", func_0026B630);
