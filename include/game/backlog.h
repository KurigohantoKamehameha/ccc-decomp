#ifndef GAME_BACKLOG_H
#define GAME_BACKLOG_H

#include "game/vec.h"

typedef struct Backlog {
    char pad0[0x44];
    void *vtable;
    void *mob;
    char pad4C[0x4];
    char bar[0x90];
    void *log;
    int fE4;
    int state;
    int fEC;
    float fF0;
    float scroll;
    float scrollOffset;
    float fFC;
} Backlog;

#endif
