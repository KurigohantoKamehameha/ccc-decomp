#ifndef GAME_SHOP_FILES_H
#define GAME_SHOP_FILES_H

#include "game/asset_buffer.h"

typedef struct ShopFiles {
    AssetBuffer text;
    void *stockFile;
    struct ShopStock *stock;
    int stockCount;
} ShopFiles;

#endif
