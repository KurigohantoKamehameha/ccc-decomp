#ifndef GAME_EVENT_FILE_H
#define GAME_EVENT_FILE_H

#include "game/ref.h"
#include "game/panel_surface.h"
#include "game/vec.h"

typedef struct EventFile {
    char name[128];
    unsigned char deferred;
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
    char pad4[0xC];
    Surface surface;
    int id;
    unsigned char negatePriority;
    char pad65[0xB];
} EventPicture;

typedef struct EventEffectFile {
    int pak;
    REF(void) data;
    int id;
} EventEffectFile;

typedef struct EventModelEntry {
    int f0;
    REF(void) model;
    int id;
} EventModelEntry;

typedef struct EventMotion {
    int slot;
    int actorId;
    char name[0x40];
    int id;
} EventMotion;

typedef struct EventMotionStart {
    int actorId;
    int slot;
    int motionId;
    unsigned char loop;
} EventMotionStart;

typedef struct EventLoadCmd {
    int type;
    char data[0x3C];
    int charaId;
    int variant;
} EventLoadCmd;

typedef struct EventLoadList {
    int count;
    char pad4[0xC];
    EventLoadCmd cmds[1];
} EventLoadList;

#endif
