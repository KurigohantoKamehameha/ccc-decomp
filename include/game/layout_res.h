#ifndef GAME_LAYOUT_RES_H
#define GAME_LAYOUT_RES_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct LayoutResEntry {
    int id;
    int count;
    int used;
    int scripts;
    REF(char) partNames;
    int vars;
} LayoutResEntry;

#endif
