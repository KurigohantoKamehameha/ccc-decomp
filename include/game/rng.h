#ifndef GAME_RNG_H
#define GAME_RNG_H

#include "game/libc_funcs.h"

struct Rng {
    unsigned int state;
    Rng() : state(rand()) {}
    unsigned short Next() { state = state * 0x343FD + 0x269EC3; return (state >> 16) & 0x7FFF; }
};

#endif
