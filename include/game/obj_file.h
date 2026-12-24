#ifndef GAME_OBJ_FILE_H
#define GAME_OBJ_FILE_H

typedef struct ObjFilePack {
    void *data;
    int count;
} ObjFilePack;

typedef struct ObjFileEntry {
    struct ObjFileEntry *prev;
    struct ObjFileEntry *next;
    unsigned int flags;
    int refs;
    union { void *data; int mode; } source;
    union { int size; int heap; } info;
    char name[0x40];
    int *packRefs;
    ObjFilePack pack;
    int heap;
    void *(*newFn)(int, int);
    void (*freeFn)(void *);
} ObjFileEntry;

typedef struct ObjFileList {
    int f0;
    ObjFileEntry *first;
} ObjFileList;

#endif
