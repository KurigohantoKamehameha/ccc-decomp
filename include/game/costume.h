#ifndef GAME_COSTUME_H
#define GAME_COSTUME_H

#include "game/texture.h"

typedef struct ColorPair {
    int from, to;
} ColorPair;

typedef struct CostumeTexture {
    int words[6];
} CostumeTexture;

typedef struct CostumeTextures {
    CostumeTexture ankle[5];
    CostumeTexture part1[5];
    CostumeTexture part2[5];
} CostumeTextures;

#endif
