#ifndef CPATHFIND_H
#define CPATHFIND_H

#include "common.h"
#include "CVector.h"

struct CPathNode {
    s16 x;          /* 0x00 */
    s16 y;          /* 0x02 */
    s8 z;           /* 0x04 */
    u8 m_width;     /* 0x05 */
    s16 m_firstLink;/* 0x06 */
    u16 m_flags;    /* 0x08 */

    inline f32 GetX() const { return (f32)x * 0.125f; }
    inline f32 GetY() const { return (f32)y * 0.125f; }
    inline f32 GetZ() const {
        f32 fz = (f32)z;
        if (z < 0) fz -= 100.0f;
        return fz;
    }
    inline CVectorPad GetPos() const {
        f32 fx = (f32)x * 0.125f;
        f32 fy = (f32)y * 0.125f;
        f32 fz = (f32)z;
        if (z < 0) fz -= 100.0f;
        CVectorPad v;
        v.x = fx;
        v.y = fy;
        v.z = fz;
        return v;
    }
    inline u32 NumLinks() const { return m_flags & 0xF; }
    inline bool IsDeadEnd() const { return (m_flags & 0x10) != 0; }
    inline bool IsDisabled() const { return (m_flags & 0x20) != 0; }
    inline bool IsBetweenLevels() const { return (m_flags & 0x40) != 0; }
    inline bool IsWaterPath() const { return (m_flags & 0x100) != 0; }
    inline u32 GetSpeedLimit() const { return (m_flags >> 10) & 3; }
    inline u32 GetSpawnRate() const { return (m_flags >> 12) & 3; }
};

struct CCarPathLink {
    u16 m_attachedToNode; /* 0x00 */
    union {
        u16 m_flags;      /* 0x02 */
        u8 m_lowFlags;    /* 0x02 */
    };

    inline u16 GetAttachedNode() const { return m_attachedToNode & 0x3FFF; }
};

struct CPathLinkInfo {
    CCarPathLink* link;   /* 0x00 */
    CPathNode* node1;     /* 0x04 */
    CPathNode* node2;     /* 0x08 */
    u16 node1Idx;         /* 0x0C */
    u16 node2Idx;         /* 0x0E */
    u16 linkIdx;          /* 0x10 */
    u16 pad;              /* 0x12 */
};

struct CPathSector {
    u16* lists[2]; /* 0x00 */
    u8 counts[2];  /* 0x08 */
    u8 pad[2];     /* 0x0A */
};

struct CPathFind {
    CPathNode* m_pathNodes;          /* 0x0000 */
    CCarPathLink* m_carPathLinks;    /* 0x0004 */
    s16* m_carPathConnections;       /* 0x0008 */
    s32 m_numPathNodes;              /* 0x000C */
    s32 m_numCarPathNodes;           /* 0x0010 */
    s32 m_numPedPathNodes;           /* 0x0014 */
    u8 m_pad18[0x658];               /* 0x0018 */
    CPathSector m_sectors[50][50];   /* 0x0670 */
    u16* m_connections;              /* 0x7BA0 */
    u32 m_pad7BA4;                   /* 0x7BA4 */
    s32 m_numCarCreationNodes;       /* 0x7BA8 */
    s32 m_carCreationIdx;            /* 0x7BAC */
    u16 m_carCreationNodes[250];     /* 0x7BB0 */
    s32 m_numPedCreationNodes;       /* 0x7DA4 */
    s32 m_pedCreationIdx;            /* 0x7DA8 */
    u16 m_pedCreationNodes[240];     /* 0x7DAC */
};

extern CPathFind* gThePaths __asm__("D_00487490");

#endif /* CPATHFIND_H */
