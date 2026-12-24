#ifndef GAME_LAYOUT_RES_H
#define GAME_LAYOUT_RES_H

#include "game/vec.h"

typedef struct LayoutResEntry {
    int id;
    int count;
    int used;
    int scripts;
    int partNames;
    int vars;
} LayoutResEntry;

#endif
