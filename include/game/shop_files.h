#ifndef GAME_SHOP_FILES_H
#define GAME_SHOP_FILES_H

#include "game/ref.h"
#include "game/asset_buffer.h"

// An entry is offered once every show flag is set, and until every hide flag is; -1 is no flag.
typedef struct ShopStock {
    int category;
    int id;
    int f8;
    int kind;
    short showFlags[2];
    short hideFlags[2];
    short var;
    short value;
} ShopStock;

typedef struct ShopFiles {
    AssetBuffer text;
    REF(void) stockFile;
    REF(ShopStock) stock;
    int stockCount;
} ShopFiles;

#endif
