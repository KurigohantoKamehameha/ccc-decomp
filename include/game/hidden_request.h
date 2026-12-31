#ifndef GAME_HIDDEN_REQUEST_H
#define GAME_HIDDEN_REQUEST_H

#include "game/ref.h"
#include "game/actor.h"

typedef struct HiddenRequestLink {
    REF(struct HiddenRequest) request;
    REF(struct HiddenRequestLink) next;
    REF(struct HiddenRequestLink) prev;
} HiddenRequestLink;

typedef struct HiddenRequest {
    REF(Actor) actor;
    int hidden;
    int othersOnly;
    HiddenRequestLink node;
} HiddenRequest;

#endif
