#ifndef GAME_SCREEN_STATE_H
#define GAME_SCREEN_STATE_H

#include "game/vec.h"

#ifdef __cplusplus
struct ScreenObject;
typedef void (ScreenObject::*ScreenStateFunc)();
#else
typedef struct ScreenStateFunc {
    short delta;
    short index;
    void *func;
} ScreenStateFunc;
#endif

typedef struct ScreenState {
    ScreenStateFunc current;
    ScreenStateFunc previous;
    int phase;
} ScreenState;

#endif
