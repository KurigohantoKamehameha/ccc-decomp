#ifndef GAME_HIDDEN_REQUEST_H
#define GAME_HIDDEN_REQUEST_H

#include "game/actor.h"

typedef struct HiddenRequestLink {
    struct HiddenRequest *request;
    struct HiddenRequestLink *next, *prev;
} HiddenRequestLink;

typedef struct HiddenRequest {
    Actor *actor;
    int hidden;
    int othersOnly;
    HiddenRequestLink node;
} HiddenRequest;

#endif
