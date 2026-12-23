#include "CDummyObject.h"

inline void* operator new(u32, void* p) { return p; }

extern "C" {
    extern void* gDummyObject_0048F0A8 __asm__("D_0048F0A8");
    extern u8 gDummyObject_004CD700[] __asm__("D_004CD700");
    extern u8 gDummyObject_004CD760[] __asm__("D_004CD760");
    extern const char gDummyObject_004990C0[] __asm__("D_004990C0");

    void CDummy_Destroy(void* self, s32 inChrg) __asm__("FUN_003a6348");
    void CDummy_Delete(void* ptr) __asm__("FUN_003a63c8");
    void RegisterClassType(void* dst, const char* name, void* obj, s32 size) __asm__("FUN_00324950");
}

CDummyObject::CDummyObject() {
    m_vtable = &gDummyObject_0048F0A8;
}

CDummyObject::CDummyObject(CObject* pObject) {
    CEntity* obj = (CEntity*)pObject;
    m_vtable = &gDummyObject_0048F0A8;
    SetModelIndexNoCreate(obj->m_nModelIndex);
    if (obj->m_pRwObject != NULL) {
        AttachToRwObject(obj->m_pRwObject);
    }
    obj->DetachFromRwObject();
    m_nType = obj->m_nType;
    m_nStatus = obj->m_nStatus;
}

void CDummyObject::Destroy(s32 inChrg) {
    m_vtable = &gDummyObject_0048F0A8;
    CDummy_Destroy(this, 0);
    if (inChrg & 1) {
        CDummy_Delete(this);
    }
}

void CDummyObject::StaticInit(s32 initialize_p, u32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        new (gDummyObject_004CD700) CDummyObject();
        RegisterClassType(gDummyObject_004CD760, gDummyObject_004990C0, gDummyObject_004CD700, sizeof(CDummyObject));
    }
}
