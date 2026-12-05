#include "CPlaceable.h"

CPlaceable::CPlaceable() {
    m_bOwnsMatrix = 0;
    m_pMatrix = NULL;
    m_matrix.right.x = 1.0f;
    m_matrix.right.y = 0.0f;
    m_matrix.right.z = 0.0f;
    m_matrix.up.x = 0.0f;
    m_matrix.up.y = 1.0f;
    m_matrix.up.z = 0.0f;
    m_matrix.at.x = 0.0f;
    m_matrix.at.y = 0.0f;
    m_matrix.at.z = 1.0f;
    m_matrix.pos.x = 0.0f;
    m_matrix.pos.y = 0.0f;
    m_matrix.pos.z = 0.0f;
}

void CPlaceable::SetHeading(f32 heading) {
    CVectorPad pos(GetPosition());
    m_matrix.SetRotateZ(heading);
    m_matrix.pos.x += pos.x;
    m_matrix.pos.y += pos.y;
    m_matrix.pos.z += pos.z;
}

__asm__(".balign 8\n");
__asm__(
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl func_003A61A0\n"
    ".type func_003A61A0, @function\n"
    "func_003A61A0:\n"
    ".ent func_003A61A0\n"
    ".word 0x27BD0050\n"
    ".word 0x00000000\n"
    ".word 0x27BD0160\n"
    ".size func_003A61A0, . - func_003A61A0\n"
    ".end func_003A61A0\n"
    ".word 0x00000000\n"
    ".set pop\n"
);

bool CPlaceable::IsWithinArea(f32 x1, f32 y1, f32 x2, f32 y2) {
    if (x2 < x1) {
        f32 tmp = x1;
        x1 = x2;
        x2 = tmp;
    }
    if (y2 < y1) {
        f32 tmp = y1;
        y1 = y2;
        y2 = tmp;
    }
    if (m_matrix.pos.x >= x1 && m_matrix.pos.x <= x2 &&
        m_matrix.pos.y >= y1 && m_matrix.pos.y <= y2) {
        return true;
    }
    return false;
}

bool CPlaceable::IsWithinArea(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) {
    if (x2 < x1) {
        f32 tmp = x1;
        x1 = x2;
        x2 = tmp;
    }
    if (y2 < y1) {
        f32 tmp = y1;
        y1 = y2;
        y2 = tmp;
    }
    if (z2 < z1) {
        f32 tmp = z1;
        z1 = z2;
        z2 = tmp;
    }
    if (m_matrix.pos.x >= x1 && m_matrix.pos.x <= x2 &&
        m_matrix.pos.y >= y1 && m_matrix.pos.y <= y2 &&
        m_matrix.pos.z >= z1 && m_matrix.pos.z <= z2) {
        return true;
    }
    return false;
}
