#ifndef GAME_DUNGEON_ICON_H
#define GAME_DUNGEON_ICON_H

#include "game/ref.h"

typedef struct DungeonIcon {
    int kind;
    int id;
    REF(const char) filename;
    REF(const char) name;
    unsigned int flags;
} DungeonIcon;

#endif
