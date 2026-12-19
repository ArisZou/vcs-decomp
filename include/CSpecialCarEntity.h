#ifndef CSPECIALCARENTITY_H
#define CSPECIALCARENTITY_H

#include "CEntity.h"

struct CSpecialCarAttachment;

struct CSpecialCarEntity : public CEntity {
    u8 m_pad060[0x100];              // 0x060..0x15F
    CSpecialCarAttachment* m_pAttachedEntity; // 0x160
    u8 m_pad164[0x18];               // 0x164..0x17B
    s32 m_nSubType;                  // 0x17C
};

struct CSpecialCarAttachment {
    union {
        u32 m_nFlags;                // 0x00..0x03
        u8 m_aFlagBytes[4];
    };
    u8 m_nUnk04;                     // 0x04
    u8 m_pad05[0x03];                // 0x05..0x07
    u16 m_nUnk08;                    // 0x08..0x09
    u8 m_aKey0A[4];                  // 0x0A..0x0D
    u8 m_pad0E[0x6A];                // 0x0E..0x77
    void* m_pData;                   // 0x78
    u8 m_pad7C[0x08];                // 0x7C..0x83
    void** m_vtable;                 // 0x84
    u8 m_pad88[0x10];                // 0x88..0x97
    CEntity* m_pUnk98;               // 0x98

    inline s32 IsType(void* typeInfo) {
        typedef s32 (*IsTypeFn)(CSpecialCarAttachment*, void*);
        return ((IsTypeFn)m_vtable[0x0C / 4])(this, typeInfo);
    }
};

struct CSpecialCarAttachmentData {
    u8 m_pad00[0x38];                // 0x00..0x37
    f32 m_fHeight;                   // 0x38
    u8 m_pad3C[0x24];                // 0x3C..0x5F
    CVector m_vecSpeed;              // 0x60..0x6B
    u8 m_pad6C[0x48];                // 0x6C..0xB3
    u8 m_nState;                     // 0xB4
    u8 m_padB5[0x0C];                // 0xB5..0xC0
    u8 m_nFlagC1;                    // 0xC1
    u8 m_padC2[0x06];                // 0xC2..0xC7
    union {
        u64 m_nFlagsC8;              // 0xC8..0xCF
        struct {
            u8 m_padC8[6];           // 0xC8..0xCD
            s8 m_nModeCE;            // 0xCE
            u8 m_padCF;              // 0xCF
        };
    };
    u8 m_padD0[0x84];                // 0xD0..0x153
    u8 m_nUnk154;                    // 0x154
    u8 m_pad155[0x13B];              // 0x155..0x28F
    s32 m_nState290;                 // 0x290
};

#endif /* CSPECIALCARENTITY_H */
