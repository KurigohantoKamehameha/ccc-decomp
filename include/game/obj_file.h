#ifndef GAME_OBJ_FILE_H
#define GAME_OBJ_FILE_H

#include "game/ref.h"

typedef struct ObjFilePack {
    REF(void) data;
    int count;
} ObjFilePack;

typedef struct ObjFileEntry {
    REF(struct ObjFileEntry) prev;
    REF(struct ObjFileEntry) next;
    unsigned int flags;
    int refs;
    union { REF(void) data; int address; } source;
    union { int size; } info;
    char name[0x40];
    REF(int) packRefs;
    ObjFilePack pack;
    int heap;
    REF_FUNCTION(void *, newFn, (int, int));
    REF_FUNCTION(void, freeFn, (void *));
} ObjFileEntry;

typedef struct ObjFileList {
    int f0;
    REF(ObjFileEntry) first;
} ObjFileList;

#endif
