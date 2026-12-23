#ifndef GAME_UV_ANIM_PAK_H
#define GAME_UV_ANIM_PAK_H

#include "game/vec.h"

typedef struct UvAnimPak {
    void *file;
    void *anims;
    int count;
    int refCount;
} UvAnimPak;

#endif
