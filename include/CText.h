#ifndef CTEXT_H
#define CTEXT_H

#include "common.h"

struct CKeyEntry {
    u16* value;
    char key[8];
};

struct CKeyArray {
    CKeyEntry* entries;
    s32 numEntries;
};

struct CData {
    u16* chars;
    s32 numChars;
};

struct CMissionTextOffsetEntry {
    char szMissionName[8];
    u32 offset;
};

struct CMissionTextOffsets {
    CMissionTextOffsetEntry data[200];
    u16 size;
};

struct ChunkHeader {
    char magic[4];
    s32 size;
};

struct CText {
    CKeyArray keyArray;
    CData data;
    CKeyArray mission_keyArray;
    CData mission_data;
    u8 encoding;
    u8 bHasMissionTextOffsets;
    u8 bIsMissionTextLoaded;
    char szMissionTableName[8];
    CMissionTextOffsets MissionTextOffsets;
    u8 bIsLoaded;
    u8 m_bUnknown991;
    u16 m_aCDErrorText[255];   // 0x992..0xB8F
    u16 m_aLoadIn2Text[255];   // 0xB90..0xD8D
    u16 m_aWrongCDText[255];   // 0xD8E..0xF8B
    u16 m_aOpenCDText[255];    // 0xF8C..0x1189
    u16 m_aNoCDText[255];      // 0x118A..0x1387
};

#endif /* CTEXT_H */
