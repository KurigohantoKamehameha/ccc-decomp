#ifndef GAME_STATE_PROP_H
#define GAME_STATE_PROP_H

#include "game/ref.h"
#include "game/screen_state.h"

typedef struct MethodValue {
    int offset;
    REF(void) func;
} MethodValue;

#endif
