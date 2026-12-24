#ifndef GAME_ACTOR_CALLBACK_H
#define GAME_ACTOR_CALLBACK_H

typedef struct ActorCallback {
    void *vtable;
    int owner;
    int handler;
} ActorCallback;

#endif
