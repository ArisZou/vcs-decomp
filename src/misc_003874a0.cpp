#include "common.h"
#include "TiXml.h"

extern "C" {
    extern void* D_00490020[];
    extern void* D_00490040[];
    extern void* D_00490060[];
    extern void* D_00490078[];
    extern void* D_004911C8[];
    extern void* D_004911E8[];
    extern void* D_00491208[];
    extern void* D_00491228[];
    extern void* D_00491248[];

    extern const char D_004B9330[];
    extern const char D_004B93B8[];
    extern const char D_004B9408[];
    extern const char D_004B9440[];
    extern const char D_004B9450[];
    extern const char D_004B94E8[];
    extern const char D_004B9508[];
    extern const char D_004B9528[];

    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void* OperatorNewArray(s32) __asm__("FUN_002bd178");
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void OperatorDeleteArray(void*) __asm__("FUN_002bd1d8");
    void FUN_002e09d8(TiXmlString*, const char*);
    void FUN_002e0a78(TiXmlString*, const char*);
    void FUN_002e0b30(TiXmlString*, const TiXmlString*);
    void FUN_002e0d70(void*, const char*);
    s32 FUN_002e0f28(const TiXmlString*, const TiXmlString*);
    void StrCpy(char*, const char*) __asm__("FUN_0045d568");
    void FUN_00460500(const char*, s32, const char*);
    void FUN_00476180(TiXmlString*);
    void FUN_00476268(TiXmlCursor*);

    void FUN_003874f8(const TiXmlString*, TiXmlString*);
    void FUN_003879c8(TiXmlNode*, TiXmlNode*);
    TiXmlNode* FUN_00387a88(TiXmlNode*, TiXmlNode*);
    void FUN_00388140(TiXmlElement*, TiXmlElement*);
    s32 FUN_00388428(TiXmlDocument*, const char*, void*);
    void FUN_003888f0(void*, void*);
    void FUN_00388998(void*, void*);
    void FUN_00388b68(TiXmlDeclaration*, TiXmlDeclaration*);
    void FUN_00388cc8(void*, void*);
    TiXmlAttribute* FUN_00388d50(TiXmlAttribute*);
    void FUN_00388ed8(TiXmlAttributeSet*, TiXmlAttribute*);
    TiXmlAttribute* FUN_00388f48(TiXmlAttributeSet*, const char*);
}

static inline void TiXmlString_init(TiXmlString* s) {
    s->m_cap = 0;
    s->m_data = 0;
    s->m_len = 0;
}

static inline u32 TiXmlString_length(const TiXmlString* s) {
    return s->m_cap ? s->m_len : 0;
}

static inline const char* TiXmlString_cstr(const TiXmlString* s) {
    return s->m_cap ? s->m_data : D_004B9330;
}

static inline TiXmlElement* TiXmlNode_ToElement(TiXmlNode* n) {
    return (n && n->type == 1) ? (TiXmlElement*)n : 0;
}

static inline TiXmlDocument* TiXmlNode_ToDocument(TiXmlNode* n) {
    return (n && n->type == 0) ? (TiXmlDocument*)n : 0;
}

extern "C" void FUN_003874a0(const TiXmlString* str, void* outString) {
    TiXmlString out;
    TiXmlString_init(&out);
    FUN_003874f8(str, &out);
    FUN_002e0d70(outString, TiXmlString_cstr(&out));
    FUN_00476180(&out);
}

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003874f8);

extern "C" TiXmlStrBuf* FUN_003877f8(TiXmlStrBuf* self, const TiXmlString* str) {
    s32 len = TiXmlString_length(str);
    self->ptr = (char*)OperatorNewArray(len + 1);
    if (self->ptr != 0) {
        StrCpy(self->ptr, TiXmlString_cstr(str));
    }
    return self;
}

extern "C" void FUN_00387868(void* self, u32 flags) {
    if (*(void**)self != 0) {
        OperatorDeleteArray(*(void**)self);
    }
    if (flags & 1) {
        FreeMemory(self);
    }
}

extern "C" TiXmlNode* FUN_003878b8(TiXmlNode* self, s32 type) {
    self->base.vtbl = D_00490078;
    FUN_00476268(&self->base.location);
    self->base.userData = 0;
    self->base.vtbl = D_00491248;
    TiXmlString_init(&self->value);
    self->type = type;
    self->parent = 0;
    self->firstChild = 0;
    self->lastChild = 0;
    self->prev = 0;
    self->next = 0;
    return self;
}

#ifdef NON_MATCHING
extern "C" void FUN_00387930(TiXmlNode* self, u32 flags) {
    self->base.vtbl = D_00491248;
    TiXmlNode* node = self->firstChild;
    while (node != 0) {
        TiXmlNode* temp = node;
        node = node->next;
        if (temp != 0) {
            ((void (*)(TiXmlNode*, s32))temp->base.vtbl[2])(temp, 3);
        }
    }
    FUN_00476180(&self->value);
    self->base.vtbl = D_00490078;
    if (flags & 1) {
        FreeMemory(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387930);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_003879c8(TiXmlNode* self, TiXmlNode* target) {
    FUN_002e0a78(&target->value, TiXmlString_cstr(&self->value));
    target->base.userData = self->base.userData;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003879c8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00387a20(TiXmlNode* self) {
    TiXmlNode* node = self->firstChild;
    if (node == 0) {
        self->lastChild = 0;
    } else {
        while (node != 0) {
            TiXmlNode* temp = node;
            node = node->next;
            if (temp != 0) {
                ((void (*)(TiXmlNode*, s32))temp->base.vtbl[2])(temp, 3);
            }
        }
        self->lastChild = 0;
    }
    self->firstChild = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387a20);
#endif

#ifdef NON_MATCHING
extern "C" TiXmlNode* FUN_00387a88(TiXmlNode* self, TiXmlNode* node) {
    node->parent = self;
    node->next = 0;
    node->prev = self->lastChild;
    if (self->lastChild != 0) {
        self->lastChild->next = node;
    } else {
        self->firstChild = node;
    }
    self->lastChild = node;
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387a88);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387AB8);

extern "C" TiXmlNode* FUN_00387ad0(TiXmlNode* self, const char* value) {
    TiXmlNode* node;
    for (node = self->firstChild; node != 0; node = node->next) {
        TiXmlString s;
        FUN_002e09d8(&s, value);
        s32 eq = FUN_002e0f28(&node->value, &s);
        FUN_00476180(&s);
        if (eq) {
            return node;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387B48);

extern "C" TiXmlNode* FUN_00387b50(TiXmlNode* self, const char* value) {
    TiXmlNode* node;
    for (node = self->next; node != 0; node = node->next) {
        TiXmlString s;
        FUN_002e09d8(&s, value);
        s32 eq = FUN_002e0f28(&node->value, &s);
        FUN_00476180(&s);
        if (eq) {
            return node;
        }
    }
    return 0;
}

extern "C" TiXmlElement* FUN_00387bc8(TiXmlNode* self) {
    TiXmlNode* node;
    for (node = self->firstChild; node != 0; node = node->next) {
        if (TiXmlNode_ToElement(node)) {
            return TiXmlNode_ToElement(node);
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387C30);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387c38);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387CAC);

extern "C" TiXmlDocument* FUN_00387cb0(TiXmlNode* self) {
    TiXmlNode* node;
    for (node = self; node != 0; node = node->parent) {
        if (TiXmlNode_ToDocument(node)) {
            return TiXmlNode_ToDocument(node);
        }
    }
    return 0;
}

extern "C" TiXmlElement* FUN_00387d08(TiXmlElement* self, const char* value) {
    FUN_003878b8(&self->node, 1);
    self->node.base.vtbl = D_00491228;
    FUN_00388d50(&self->attributeSet.sentinel);
    self->node.lastChild = 0;
    self->node.firstChild = 0;
    FUN_002e0a78(&self->node.value, value);
    return self;
}

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387D68);

#ifdef NON_MATCHING
extern "C" void FUN_00387dc8(TiXmlElement* self) {
    FUN_00387a20(&self->node);
    TiXmlAttributeSet* set = &self->attributeSet;
    TiXmlAttribute* node;
    while ((node = (set->sentinel.next == &set->sentinel) ? 0 : set->sentinel.next) != 0) {
        FUN_00388ed8(set, node);
        if (node != 0) {
            ((void (*)(TiXmlAttribute*, s32))node->base.vtbl[2])(node, 3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387dc8);
#endif

extern "C" const char* FUN_00387e40(TiXmlElement* self, const char* name) {
    TiXmlAttribute* node = FUN_00388f48(&self->attributeSet, name);
    if (node != 0) {
        return TiXmlString_cstr(&node->value);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387E80);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387eb0);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387fd8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388140);

extern "C" TiXmlElement* FUN_00388210(TiXmlElement* self) {
    TiXmlElement* clone = FUN_00387d08((TiXmlElement*)AllocMemory(sizeof(TiXmlElement)), TiXmlString_cstr(&self->node.value));
    if (clone == 0) {
        return 0;
    }
    FUN_00388140(self, clone);
    return clone;
}

extern "C" TiXmlDocument* FUN_00388288(TiXmlDocument* self) {
    FUN_003878b8(&self->node, 0);
    self->node.base.vtbl = D_00490020;
    TiXmlString_init(&self->errorDesc);
    FUN_00476268(&self->errorLocation);
    self->tabsize = 4;
    self->error = 0;
    self->errorId = 0;
    FUN_002e0a78(&self->errorDesc, D_004B9330);
    self->errorLocation.col = 0;
    self->errorLocation.row = 0;
    return self;
}

extern "C" TiXmlDocument* FUN_00388308(TiXmlDocument* self, const char* documentName) {
    FUN_003878b8(&self->node, 0);
    self->node.base.vtbl = D_00490020;
    TiXmlString_init(&self->errorDesc);
    FUN_00476268(&self->errorLocation);
    self->tabsize = 4;
    FUN_002e0a78(&self->node.value, documentName);
    self->error = 0;
    self->errorId = 0;
    FUN_002e0a78(&self->errorDesc, D_004B9330);
    self->errorLocation.col = 0;
    self->errorLocation.row = 0;
    return self;
}

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_003883A0);

extern "C" s32 FUN_003883a8(TiXmlDocument* self, void* encoding) {
    TiXmlStrBuf filename;
    FUN_003877f8(&filename, &self->node.value);
    if (filename.ptr != 0 && FUN_00388428(self, filename.ptr, encoding)) {
        FUN_00387868(&filename, 2);
        return 1;
    }
    FUN_00387868(&filename, 2);
    return 0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00388420);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388428);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_003885E8);

extern "C" void FUN_003885f0(TiXmlDocument* self, TiXmlDocument* copy) {
    FUN_003879c8(&self->node, &copy->node);
    copy->error = self->error;
    FUN_002e0a78(&copy->errorDesc, TiXmlString_cstr(&self->errorDesc));
    for (TiXmlNode* node = self->node.firstChild; node != 0; node = node->next) {
        TiXmlNode* cloned = ((TiXmlNode* (*)(TiXmlNode*))node->base.vtbl[6])(node);
        FUN_00387a88(&copy->node, cloned);
    }
}

extern "C" TiXmlDocument* FUN_00388680(TiXmlDocument* self) {
    TiXmlDocument* clone = (TiXmlDocument*)AllocMemory(sizeof(TiXmlDocument));
    clone = FUN_00388288(clone);
    if (clone == 0) {
        return 0;
    }
    FUN_003885f0(self, clone);
    return clone;
}

extern "C" void FUN_003886d8(TiXmlDocument* self, void* stream) {
    for (TiXmlNode* node = self->node.firstChild; node != 0; node = node->next) {
        ((void (*)(TiXmlNode*, void*))node->base.vtbl[4])(node, stream);
        if (TiXmlNode_ToElement(node)) {
            break;
        }
    }
}

extern "C" TiXmlAttribute* FUN_00388738(TiXmlAttribute* self) {
    TiXmlAttribute* next = self->next;
    if (TiXmlString_length(&next->value) == 0 && TiXmlString_length(&next->name) == 0) {
        return 0;
    }
    return self->next;
}

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388780);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00388868);

extern "C" void FUN_003888f0(void* a0, void* a1) {
    FUN_003879c8((TiXmlNode*)a0, (TiXmlNode*)a1);
}

__asm__(".balign 8\n");

extern "C" TiXmlNode* FUN_00388910(TiXmlNode* self) {
    TiXmlNode* clone = (TiXmlNode*)AllocMemory(sizeof(TiXmlNode));
    FUN_003878b8(clone, 2);
    clone->base.vtbl = D_00491208;
    if (clone == 0) {
        return 0;
    }
    FUN_003888f0(self, clone);
    return clone;
}

extern "C" void FUN_00388978(void* a0, void* a1) {
    FUN_003874a0((TiXmlString*)((char*)a0 + 0x20), a1);
}

extern "C" void FUN_00388998(void* a0, void* a1) {
    FUN_003879c8((TiXmlNode*)a0, (TiXmlNode*)a1);
}

__asm__(".balign 8\n");

extern "C" TiXmlNode* FUN_003889b8(TiXmlNode* self) {
    TiXmlNode* clone = (TiXmlNode*)AllocMemory(sizeof(TiXmlNode));
    const char* empty = D_004B9330;
    FUN_003878b8(clone, 4);
    clone->base.vtbl = D_00490040;
    FUN_002e0a78(&clone->value, empty);
    if (clone == 0) {
        return 0;
    }
    FUN_00388998(self, clone);
    return clone;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00388A40);

extern "C" void FUN_00388b68(TiXmlDeclaration* self, TiXmlDeclaration* copy) {
    FUN_003879c8(&self->node, &copy->node);
    FUN_002e0b30(&copy->version, &self->version);
    FUN_002e0b30(&copy->encoding, &self->encoding);
    FUN_002e0b30(&copy->standalone, &self->standalone);
}

extern "C" TiXmlDeclaration* FUN_00388bc0(TiXmlDeclaration* self) {
    TiXmlDeclaration* clone = (TiXmlDeclaration*)AllocMemory(sizeof(TiXmlDeclaration));
    FUN_003878b8(&clone->node, 5);
    clone->node.base.vtbl = D_004911E8;
    TiXmlString_init(&clone->version);
    TiXmlString_init(&clone->encoding);
    TiXmlString_init(&clone->standalone);
    if (clone == 0) {
        return 0;
    }
    FUN_00388b68(self, clone);
    return clone;
}

extern "C" void FUN_00388c58(TiXmlNode* self, void* stream) {
    FUN_002e0d70(stream, D_004B9440);
    FUN_002e0d70(stream, TiXmlString_cstr(&self->value));
    FUN_002e0d70(stream, D_004B9450);
}

extern "C" void FUN_00388cc8(void* a0, void* a1) {
    FUN_003879c8((TiXmlNode*)a0, (TiXmlNode*)a1);
}

__asm__(".balign 8\n");

extern "C" TiXmlNode* FUN_00388ce8(TiXmlNode* self) {
    TiXmlNode* clone = (TiXmlNode*)AllocMemory(sizeof(TiXmlNode));
    FUN_003878b8(clone, 3);
    clone->base.vtbl = D_004911C8;
    if (clone == 0) {
        return 0;
    }
    FUN_00388cc8(self, clone);
    return clone;
}

extern "C" TiXmlAttribute* FUN_00388d50(TiXmlAttribute* self) {
    self->base.vtbl = D_00490078;
    FUN_00476268(&self->base.location);
    self->base.userData = 0;
    self->base.vtbl = D_00490060;
    TiXmlString_init(&self->name);
    TiXmlString_init(&self->value);
    self->document = 0;
    self->next = self;
    self->prev = self;
    return self;
}

extern "C" void FUN_00388dc0(TiXmlAttributeSet* self, u32 flags) {
    if (self->sentinel.next != &self->sentinel) {
        FUN_00460500(D_004B93B8, 0x4F0, D_004B94E8);
    }
    if (self->sentinel.prev != &self->sentinel) {
        FUN_00460500(D_004B93B8, 0x4F1, D_004B9508);
    }
    FUN_00476180(&self->sentinel.value);
    FUN_00476180(&self->sentinel.name);
    self->sentinel.base.vtbl = D_00490078;
    if (flags & 1) {
        FreeMemory(self);
    }
}

extern "C" void FUN_00388e58(TiXmlAttributeSet* self, TiXmlAttribute* addMe) {
    if (FUN_00388f48(self, TiXmlString_cstr(&addMe->name)) != 0) {
        FUN_00460500(D_004B93B8, 0x4F7, D_004B9528);
    }
    addMe->next = &self->sentinel;
    addMe->prev = self->sentinel.prev;
    self->sentinel.prev->next = addMe;
    self->sentinel.prev = addMe;
}

#ifdef NON_MATCHING
extern "C" void FUN_00388ed8(TiXmlAttributeSet* self, TiXmlAttribute* removeMe) {
    for (TiXmlAttribute* node = self->sentinel.next; node != &self->sentinel; node = node->next) {
        if (node == removeMe) {
            node->prev->next = node->next;
            node->next->prev = node->prev;
            node->prev = 0;
            node->next = 0;
            return;
        }
    }
    FUN_00460500(D_004B93B8, 0x50F, D_004B9408);
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388ed8);
#endif

extern "C" TiXmlAttribute* FUN_00388f48(TiXmlAttributeSet* self, const char* name) {
    for (TiXmlAttribute* node = self->sentinel.next; node != &self->sentinel; node = node->next) {
        TiXmlString s;
        FUN_002e09d8(&s, name);
        s32 eq = FUN_002e0f28(&node->name, &s);
        FUN_00476180(&s);
        if (eq) {
            return node;
        }
    }
    return 0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00388FD0);
