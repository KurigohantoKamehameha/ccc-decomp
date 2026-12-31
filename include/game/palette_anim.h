#ifndef GAME_PALETTE_ANIM_H
#define GAME_PALETTE_ANIM_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct PaletteAnim {
    int colors[256];
    int index;
    REF(void) savedClut;
    REF(void) originalPalette;
    REF(void) texture;
    unsigned char row;
    unsigned char start;
    unsigned char backwards;
    unsigned char count;
    float time;
    float speed;
    char pad41C[0x4];
} PaletteAnim;

#endif
