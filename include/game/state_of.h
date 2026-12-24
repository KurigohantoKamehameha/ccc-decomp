#ifndef GAME_STATE_OF_H
#define GAME_STATE_OF_H

#include "game/state_prop.h"

template <class T>
struct StateOf {
    StateProp state;
    T params;
};

#endif
