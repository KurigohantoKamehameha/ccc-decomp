#ifndef GAME_SCREEN_STATE_H
#define GAME_SCREEN_STATE_H

#include "game/ref.h"
#include "game/vec.h"

#if defined(__cplusplus) && defined(CCC_PORT)
// The original compiler's layout. Others compare only the first word of their own method pointers, which is 0 here.
struct ScreenStateFunc {
    short delta;
    short index;
    REF(void) func;

    bool operator==(const ScreenStateFunc &other) const
    {
        return delta == other.delta && index == other.index && func == other.func;
    }

    bool operator!=(const ScreenStateFunc &other) const { return !(*this == other); }
};
#elif defined(__cplusplus)
struct ScreenObject;
typedef void (ScreenObject::*ScreenStateFunc)();
#else
typedef struct ScreenStateFunc {
    short delta;
    short index;
    REF(void) func;
} ScreenStateFunc;
#endif

typedef struct ScreenState {
    ScreenStateFunc current;
    ScreenStateFunc previous;
    int phase;
} ScreenState;

#endif
