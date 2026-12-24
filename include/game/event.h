#ifndef GAME_EVENT_H
#define GAME_EVENT_H

#include "game/vec.h"

#include "game/event_res.h"

#include "game/script_state.h"

typedef struct Event {
    int state;
    int scriptOffset;
    char pad8[0x7C];
    unsigned char keepActorsVisible;
    char pad85[0x3];
    int hiddenActors[20];
    int hiddenActorCount;
    unsigned char replaceNextPak;
    char padDD[0x3];
    Script script;
    EventRes *res;
    unsigned char skip;
    char pad1C5[0x3];
} Event;

#endif
