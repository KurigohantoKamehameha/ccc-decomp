#ifndef GAME_EVENT_MODEL_H
#define GAME_EVENT_MODEL_H

#include "game/vec.h"

typedef struct EventModel {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void *obj;
    int state;
    int texBank;
    int layoutRes;
    int resTable;
} EventModel;

#endif
