#include "CDummyObject.h"

inline void* operator new(u32, void* p) { return p; }

extern "C" {
    extern void* D_0048F0A8;
    extern u8 D_004CD700[];
    extern u8 D_004CD760[];
    extern const char D_004990C0[];

    void FUN_003a6348(void* self, s32 inChrg);
    void FUN_003a63c8(void* ptr);
    void FUN_00324950(void* dst, const char* name, void* obj, s32 size);
}

CDummyObject::CDummyObject() {
    m_vtable = &D_0048F0A8;
}

CDummyObject::CDummyObject(CObject* pObject) {
    CEntity* obj = (CEntity*)pObject;
    m_vtable = &D_0048F0A8;
    SetModelIndexNoCreate(obj->m_nModelIndex);
    if (obj->m_pRwObject != NULL) {
        AttachToRwObject(obj->m_pRwObject);
    }
    obj->DetachFromRwObject();
    m_nType = obj->m_nType;
    m_nStatus = obj->m_nStatus;
}

extern "C" void FUN_00102c68(CEntity* self, s32 inChrg) {
    self->m_vtable = &D_0048F0A8;
    FUN_003a6348(self, 0);
    if (inChrg & 1) {
        FUN_003a63c8(self);
    }
}

extern "C" void FUN_00102cc0(s32 a0, u32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        new (D_004CD700) CDummyObject();
        FUN_00324950(D_004CD760, D_004990C0, D_004CD700, 0x60);
    }
}
