#ifndef GAME_BACKLOG_H
#define GAME_BACKLOG_H

#include "game/vec.h"

typedef struct Mob Mob;

typedef struct Backlog {
    char pad0[0x44];
    void *vtable;
    Mob *mob;
    char pad4C[0x4];
    char bar[0x90];
    void *log;
    int step;
    int state;
    int lastLineKind;
    float lineHeight;
    float scroll;
    float scrollOffset;
    float scrollMax;
} Backlog;

#endif
