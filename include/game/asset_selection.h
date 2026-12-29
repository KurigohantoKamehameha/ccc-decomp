#ifndef GAME_ASSET_SELECTION_H
#define GAME_ASSET_SELECTION_H

#include "game/bool.h"

typedef struct AssetSelection {
    int group;
    int level;
    int value;
    bool unlocked;
    bool cleared;
} AssetSelection;

#endif
