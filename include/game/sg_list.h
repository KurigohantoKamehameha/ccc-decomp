#ifndef GAME_SG_LIST_H
#define GAME_SG_LIST_H

#include "game/asset_selection.h"

typedef struct GalleryList {
    AssetSelection entries[9];
    int ids[9];
    int variants[9];
    int images[9];
    int count;
} GalleryList;

#endif
