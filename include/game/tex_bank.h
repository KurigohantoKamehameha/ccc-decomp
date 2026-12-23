#ifndef GAME_TEX_BANK_H
#define GAME_TEX_BANK_H

#include "game/vec.h"

typedef struct TexBankEntry {
    int id;
    int count;
    void *textures;
    void *file;
} TexBankEntry;

#endif
