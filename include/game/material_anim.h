#ifndef GAME_MATERIAL_ANIM_H
#define GAME_MATERIAL_ANIM_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct MaterialAnim {
    REF(void) data;
    int f4;
    unsigned int flags;
} MaterialAnim;

#endif
