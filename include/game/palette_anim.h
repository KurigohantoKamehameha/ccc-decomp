#ifndef GAME_PALETTE_ANIM_H
#define GAME_PALETTE_ANIM_H

#include "game/vec.h"

typedef struct PaletteAnim {
    int colors[256];
    int f400;
    void *savedClut;
    void *f408;
    void *texture;
    unsigned char row;
    unsigned char start;
    unsigned char backwards;
    unsigned char count;
    float time;
    float speed;
} PaletteAnim;

#endif
