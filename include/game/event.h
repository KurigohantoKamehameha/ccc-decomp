#ifndef GAME_EVENT_H
#define GAME_EVENT_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/event_res.h"

#include "game/script_state.h"

// Event::state
enum {
    EVENT_IDLE = 0,
    EVENT_REQUESTED = 1,
    EVENT_LOADING = 2,
    EVENT_PREPARE_SCRIPT = 3,
    EVENT_RUNNING = 4,
    EVENT_DONE = 6
};

typedef struct ActorRestore {
    int actorId;
    int level;
    int who;
} ActorRestore;

typedef struct Event {
    int state;
    int scriptOffset;
    ActorRestore restores[10];
    int restoreCount;
    unsigned char keepActorsVisible;
    char pad85[0x3];
    int hiddenActors[20];
    int hiddenActorCount;
    unsigned char replaceNextPak;
    char padDD[0x3];
    Script script;
    REF(EventRes) res;
    unsigned char skip;
    char pad1C5[0x3];
} Event;

#endif
