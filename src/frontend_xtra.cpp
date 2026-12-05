#include "common.h"
#include "FrontendXtra.h"

extern "C" {

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", FUN_002f0b20);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", FUN_002f0d10);

void FUN_002f0f68(CFrontendXtraWidget* self) {
    if (self->m_nType != 0xC) {
        if (self->m_nType == 0xD && self->m_nSelected == 9) {
            if (self->m_nPrevSelected == 8) {
                self->m_nSelected = 0;
                return;
            }
            self->m_nSelected = 8;
            return;
        }
    } else {
        self->m_nSelected = 2;
    }
}

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", FUN_002f0fb8);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F13D0);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1530);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1540);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1550);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1568);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1578);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", FUN_002f1d38);

INCLUDE_ASM("asm/nonmatchings/frontend_xtra", func_002F1E90);

}
