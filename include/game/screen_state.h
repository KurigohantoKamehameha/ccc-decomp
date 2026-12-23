#ifndef GAME_SCREEN_STATE_H
#define GAME_SCREEN_STATE_H

#include "game/vec.h"

typedef struct MethodPtr {
    short delta;
    short index;
    void *func;
} MethodPtr;

typedef struct ScreenState {
    MethodPtr current;
    MethodPtr previous;
    int phase;
} ScreenState;

#ifdef __cplusplus
struct ScreenObject;
typedef void (ScreenObject::*ScreenStateFunc)();
struct ScreenStateRef {
    ScreenStateFunc current;
    ScreenStateFunc previous;
    int phase;
};
#endif

#endif
