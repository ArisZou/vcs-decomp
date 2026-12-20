#ifndef CINSTANCELIST_H
#define CINSTANCELIST_H

#include "common.h"
#include "CVector.h"

class CQuaternion;
struct CInstanceList;

struct CAnimBlendSequence {
    u16 m_nFlags;      // 0x00
    s16 m_nNumFrames;  // 0x02
    u8* m_pKeyFrames;  // 0x04
    s16 m_nBoneTag;    // 0x08

    inline bool HasTranslation() const { return (m_nFlags & 2) != 0; }
};

struct CAnimBlendKeyFrameTransCompressed {
    s16 m_aRotation[4];     // 0x00..0x07 (fixed point 4096)
    s16 m_nDeltaTime;       // 0x08..0x09
    s16 m_aTranslation[3];  // 0x0A..0x0F (fixed point 1024)
};

struct CInstanceNode {
    f32            m_fTheta;         // 0x00
    f32            m_fInvSin;        // 0x04
    s32            m_nFrameA;        // 0x08
    s32            m_nFrameB;        // 0x0C
    f32            m_fRemainingTime; // 0x10
    void*          m_pObjectDay;     // 0x14
    CInstanceList* m_pParent;        // 0x18
    void*          m_pObjectNight;   // 0x1C

    void Init() __asm__("FUN_002805d0");
    CInstanceNode* CopyFrom(const CInstanceNode* src) __asm__("FUN_00281288");
    s32 NextKeyFrameCompressed(void);
    void CalcDeltasCompressed(void);
    s32 FindKeyFrameCompressed(f32 t);
    void GetCurrentTranslationCompressed(CVectorPad* outTrans, f32 weight);
    void GetEndTranslationCompressed(CVectorPad* outTrans, f32 weight);
    s32 UpdateCompressed(CVector* outTrans, CQuaternion* outRot, f32 weight);
};

struct CInstanceList {
    CInstanceList* m_pNext;        // 0x00
    CInstanceList* m_pPrev;        // 0x04
    u32            m_nFlags;       // 0x08
    f32            m_fTimeStep;    // 0x0C
    f32            m_fBlendAmount; // 0x10
    u32            m_nUnk14;       // 0x14
    s32            m_nNumNodes;    // 0x18
    CInstanceNode* m_pNodes;       // 0x1C
    void*          m_pDefinition;  // 0x20
    f32            m_fUnk24;       // 0x24
    f32            m_fAlpha;       // 0x28
    f32            m_fScale;       // 0x2C
    u16            m_nUnk30;       // 0x30
    u16            m_nUnk32;       // 0x32
    s32            m_nState;       // 0x34
    s32            m_nParam1;      // 0x38
    s32            m_nParam2;      // 0x3C
    u32            m_nUnk40;       // 0x40
};

#endif /* CINSTANCELIST_H */
