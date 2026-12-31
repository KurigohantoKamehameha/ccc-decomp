#ifndef GAME_UV_ANIM_PAK_H
#define GAME_UV_ANIM_PAK_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct UvAnimPakEntry {
    char pad0[0x1C];
    REF(void) data;
    int id;
} UvAnimPakEntry;

typedef struct UvAnimPak {
    REF(void) file;
    REF(UvAnimPakEntry) anims;
    int count;
    int refCount;
} UvAnimPak;

#endif
