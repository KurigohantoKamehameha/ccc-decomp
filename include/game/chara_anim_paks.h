#ifndef GAME_CHARA_ANIM_PAKS_H
#define GAME_CHARA_ANIM_PAKS_H

typedef struct CharaAnim {
    void *data;
    int f4;
    int flags;
} CharaAnim;

typedef struct CharaAnimPaks {
    void *file;
    CharaAnim *anims;
    int count;
} CharaAnimPaks;

#endif
