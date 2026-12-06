#ifndef TIXML_H
#define TIXML_H

#include "common.h"

struct TiXmlDocument;
struct TiXmlElement;

struct TiXmlString {
    char* m_data;
    u32 m_cap;
    u32 m_len;
};

struct TiXmlCursor {
    s32 row;
    s32 col;
};

struct TiXmlBase {
    TiXmlCursor location;
    void* userData;
    void** vtbl;
};

struct TiXmlNode {
    TiXmlBase base;
    TiXmlNode* parent;
    s32 type;
    TiXmlNode* firstChild;
    TiXmlNode* lastChild;
    TiXmlString value;
    TiXmlNode* prev;
    TiXmlNode* next;
};

struct TiXmlAttribute {
    TiXmlBase base;
    TiXmlDocument* document;
    TiXmlString name;
    TiXmlString value;
    TiXmlAttribute* prev;
    TiXmlAttribute* next;
};

struct TiXmlAttributeSet {
    TiXmlAttribute sentinel;
};

struct TiXmlElement {
    TiXmlNode node;
    TiXmlAttributeSet attributeSet;
};

struct TiXmlDocument {
    TiXmlNode node;
    s32 error;
    s32 errorId;
    TiXmlString errorDesc;
    s32 tabsize;
    TiXmlCursor errorLocation;
};

struct TiXmlDeclaration {
    TiXmlNode node;
    TiXmlString version;
    TiXmlString encoding;
    TiXmlString standalone;
};

struct TiXmlStrBuf {
    char* ptr;
};

#endif
