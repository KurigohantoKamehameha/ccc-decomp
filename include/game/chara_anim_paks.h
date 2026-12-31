#ifndef GAME_CHARA_ANIM_PAKS_H
#define GAME_CHARA_ANIM_PAKS_H

#include "game/ref.h"

typedef struct CharaAnim {
    REF(void) data;
    int f4;
    int flags;
} CharaAnim;

typedef struct CharaAnimPaks {
    REF(void) file;
    REF(CharaAnim) anims;
    int count;
} CharaAnimPaks;

#endif
