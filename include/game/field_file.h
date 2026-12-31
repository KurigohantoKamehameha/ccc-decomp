#ifndef GAME_FIELD_FILE_H
#define GAME_FIELD_FILE_H

#include "game/ref.h"


typedef struct FieldFileEntry {
    int type;
    char name[0x3C];
} FieldFileEntry;

typedef struct FieldFileList {
    int count;
    char pad4[0xC];
    FieldFileEntry entries[1];
} FieldFileList;

typedef struct FieldPack {
    int id;
    REF(void) pack;
} FieldPack;

typedef struct FieldPackList {
    int count;
    REF(REF(FieldPack)) data;
} FieldPackList;

#endif
