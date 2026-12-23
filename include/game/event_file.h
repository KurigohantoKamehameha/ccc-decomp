#ifndef GAME_EVENT_FILE_H
#define GAME_EVENT_FILE_H

#include "game/vec.h"

typedef struct EventFile {
    char name[128];
    unsigned char f80;
    char pad81[0x3];
    int id;
} EventFile;

typedef struct EventMemory {
    char name[128];
    int id;
} EventMemory;

typedef struct EventHandle {
    int handle;
    int id;
} EventHandle;

typedef struct EventTexture {
    int bank;
    char name[0x5C];
    int id;
    char pad64[0xC];
} EventTexture;

typedef struct EventMotionPak {
    int pak;
    void *data;
    int id;
} EventMotionPak;

typedef struct EventModelEntry {
    int f0;
    void *model;
    int id;
} EventModelEntry;

typedef struct EventPicture {
    int f0;
    int f4;
    char name[0x40];
    int id;
} EventPicture;

#endif
