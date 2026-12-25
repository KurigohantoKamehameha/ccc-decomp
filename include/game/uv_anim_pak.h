#ifndef GAME_UV_ANIM_PAK_H
#define GAME_UV_ANIM_PAK_H

#include "game/vec.h"

typedef struct UvAnimPakEntry {
    char pad0[0x1C];
    void *data;
    int id;
} UvAnimPakEntry;

typedef struct UvAnimPak {
    void *file;
    UvAnimPakEntry *anims;
    int count;
    int refCount;
} UvAnimPak;

#endif
