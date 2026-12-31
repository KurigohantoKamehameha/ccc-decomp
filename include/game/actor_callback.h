#ifndef GAME_ACTOR_CALLBACK_H
#define GAME_ACTOR_CALLBACK_H

#include "game/ref.h"

typedef struct ActorCallback {
    REF(void) vtable;
    int owner;
    int handler;
} ActorCallback;

#endif
