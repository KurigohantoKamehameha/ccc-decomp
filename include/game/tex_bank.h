#ifndef GAME_TEX_BANK_H
#define GAME_TEX_BANK_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct TexBankEntry {
    int id;
    int count;
    REF(void) textures;
    REF(void) file;
} TexBankEntry;

#endif
