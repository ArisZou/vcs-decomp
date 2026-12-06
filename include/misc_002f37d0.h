#pragma once

#include "common.h"
#include "CVector.h"

// Render-register node written by the builder helpers in misc_002f37d0.
struct RenderRegisterNode {
    CVectorPad m_vVec0; // 0x00
    CVectorPad m_vVec1; // 0x10
    u32 m_nMode;        // 0x20
    u32 m_nFlags;       // 0x24
};
