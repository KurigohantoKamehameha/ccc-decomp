#ifndef GAME_EVENT_FILE_H
#define GAME_EVENT_FILE_H

#include "game/vec.h"

typedef struct EventFile {
    char name[128];
    unsigned char f80;
    char pad81[0x3];
    int id;
} EventFile;

typedef struct EventPakName {
    char name[128];
    int id;
} EventPakName;

typedef struct EventHandle {
    int handle;
    int id;
} EventHandle;

typedef struct EventPicture {
    int bank;
    char name[0x5C];
    int id;
    char pad64[0xC];
} EventPicture;

typedef struct EventEffectFile {
    int pak;
    void *data;
    int id;
} EventEffectFile;

typedef struct EventModelEntry {
    int f0;
    void *model;
    int id;
} EventModelEntry;

typedef struct EventMotion {
    int slot;
    int actorId;
    char name[0x40];
    int id;
} EventMotion;

#endif
