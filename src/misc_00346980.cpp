#include "common.h"
#include "RwTexture.h"
#include "CPool.h"

extern "C" {

extern void* D_004887B8;
extern f32 vecTestResistance[4] __asm__("D_006F2B20");
extern RwLLLink D_006F2B30;
extern CPool* CTxdStore_ms_pTxdPool __asm__("D_00489ECC");
extern char D_004B84B0[];

RwTexture* FUN_00346b80(const char* name);
s32 CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
s32 StrCaseCmp(const char* a, const char* b) __asm__("FUN_00461b00");
s32 CKeyGen_GetUppercaseKey(const char* name) __asm__("FUN_00366480");

void FUN_00346980(s32 init, s32 priority) {
    if (priority == 0xFFFF && init != 0) {
        vecTestResistance[0] = 0.9995f;
        vecTestResistance[1] = 0.9f;
        vecTestResistance[2] = 0.95f;
    }
}

void FUN_003469d0(void) {
    FUN_00346980(1, 0xFFFF);
}

void* FUN_003469f0(void) {
    return D_004887B8;
}

void* FUN_00346a00(void* p) {
    return D_004887B8 = p;
}

RwTexDictionary* FUN_00346a10(RwTexDictionary* dict, s32 (*callback)(RwTexture*, void*), void* data) {
    RwLLLink* node = dict->texturesInDict.next;
    while (node != &dict->texturesInDict) {
        RwTexture* tex = (RwTexture*)((u8*)node - 8);
        RwLLLink* next = node->next;
        if (callback(tex, data) == 0)
            break;
        node = next;
    }
    return dict;
}

RwTexture* FUN_00346a80(RwTexDictionary* dict, const char* name) {
    RwLLLink* end = &dict->texturesInDict;
    RwLLLink* node = end->next;
    while (node != end) {
        RwTexture* tex = (RwTexture*)((u8*)node - 8);
        if (tex->name && StrCaseCmp(tex->name, name) == 0)
            return tex;
        node = node->next;
    }
    return NULL;
}

RwTexture* FUN_00346b00(RwTexDictionary* dict, s32 hash) {
    RwLLLink* end = &dict->texturesInDict;
    RwLLLink* node = end->next;
    while (node != end) {
        RwTexture* tex = (RwTexture*)((u8*)node - 8);
        if (tex->name && CKeyGen_GetUppercaseKey(tex->name) == hash)
            return tex;
        node = node->next;
    }
    return NULL;
}

__asm__(".balign 8\n");

RwTexture* FUN_00346b80(const char* name) {
    if (D_004887B8 != NULL) {
        RwTexture* tex = FUN_00346a80((RwTexDictionary*)D_004887B8, name);
        if (tex == NULL) {
            s32 id = CTxdStore_FindTxdSlot(D_004B84B0);
            if (id != -1) {
                TxdDef* def = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(id);
                tex = FUN_00346a80(def->texDict, name);
            }
        }
        return tex;
    }

    RwLLLink* end = &D_006F2B30;
    RwLLLink* node = end->next;
    while (node != end) {
        RwTexture* tex = FUN_00346a80((RwTexDictionary*)((u8*)node - 0x10), name);
        if (tex)
            return tex;
        node = node->next;
    }
    return NULL;
}

void** FUN_00346c80(const char* name) {
    RwTexture* tex = FUN_00346b80(name);
    if (tex) {
        tex->refCount++;
        return (void**)tex;
    }
    return NULL;
}

void FUN_00346cc0(s32 init, s32 priority) {
    if (priority == 0xFFFF && init != 0) {
        D_006F2B30.next = &D_006F2B30;
        D_006F2B30.prev = &D_006F2B30;
    }
}

void FUN_00346ce8(void) {
    FUN_00346cc0(1, 0xFFFF);
}

}
