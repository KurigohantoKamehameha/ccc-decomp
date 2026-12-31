#ifndef GAME_EVENT_MODEL_H
#define GAME_EVENT_MODEL_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct EventModel {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    REF(void) obj;
    int state;
    int texBank;
    int layoutRes;
    int resTable;
    char pad5C[0xC];
    int motion;
    char path[0xFF];
} EventModel;

#endif
