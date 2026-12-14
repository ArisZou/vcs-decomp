#ifndef CDUMMYOBJECT_H
#define CDUMMYOBJECT_H

#include "CEntity.h"

class CObject;

class CDummyObject : public CDummy {
public:
    CDummyObject() __asm__("FUN_00102b70");
    CDummyObject(CObject* pObject) __asm__("FUN_00102ba8");
    void Destroy(s32 inChrg) __asm__("FUN_00102c68");
    static void StaticInit(s32 initialize_p, u32 priority) __asm__("FUN_00102cc0");
};

#endif /* CDUMMYOBJECT_H */
