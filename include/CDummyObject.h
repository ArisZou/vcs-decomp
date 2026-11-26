#ifndef CDUMMYOBJECT_H
#define CDUMMYOBJECT_H

#include "CEntity.h"

class CObject;

class CDummyObject : public CDummy {
public:
    CDummyObject() __asm__("FUN_00102b70");
    CDummyObject(CObject* pObject) __asm__("FUN_00102ba8");
};

#endif /* CDUMMYOBJECT_H */
